#include "core/storage/FileStorage.h"
#include "core/storage/PasswordHasher.h"
#include <QDir>
#include <QFile>
#include <QStringList>
#include <QTextStream>
#include <QStringConverter>
#include <utility>

namespace {
// FileStorage dùng định dạng text thuần để báo cáo OOP dễ giải thích và dễ mở
// bằng Notepad. Vì vậy cần các hàm parse/escape nhỏ để tránh lỗi khi người dùng
// nhập dấu phân cách hoặc khi file bị sửa tay.
QString boolText(bool value) { return value ? "1" : "0"; }

QString encodeField(QString value) {
    // Escape tối thiểu cho định dạng id|field|field. Không dùng JSON để giữ đúng
    // yêu cầu lưu file text đơn giản, nhưng vẫn tránh vỡ cột khi có ký tự đặc biệt.
    value.replace("\\", "\\\\");
    value.replace("|", "\\p");
    value.replace("\n", "\\n");
    value.replace("\r", "\\r");
    return value;
}

QString decodeField(QString value) {
    QString result;
    result.reserve(value.size());
    bool escaping = false;
    for (const QChar ch : value) {
        if (!escaping) {
            if (ch == '\\') escaping = true;
            else result.append(ch);
            continue;
        }

        if (ch == 'p') result.append('|');
        else if (ch == 'n') result.append('\n');
        else if (ch == 'r') result.append('\r');
        else result.append(ch);
        escaping = false;
    }
    if (escaping) result.append('\\');
    return result;
}

QStringList splitRecord(const QString& line) {
    // Tách dòng theo dấu | nhưng vẫn tôn trọng escape \p. Nhờ đó file cũ chưa
    // escape vẫn đọc được, còn file mới an toàn hơn.
    QStringList fields;
    QString current;
    bool escaping = false;
    for (const QChar ch : line) {
        if (!escaping && ch == '|') {
            fields.push_back(decodeField(current));
            current.clear();
            continue;
        }
        if (!escaping && ch == '\\') {
            escaping = true;
            current.append(ch);
            continue;
        }
        escaping = false;
        current.append(ch);
    }
    fields.push_back(decodeField(current));
    return fields;
}

bool parseInt(const QString& text, int& out) {
    bool ok = false;
    const int value = text.trimmed().toInt(&ok);
    if (!ok) return false;
    out = value;
    return true;
}

bool parseDouble(const QString& text, double& out) {
    bool ok = false;
    const double value = text.trimmed().toDouble(&ok);
    if (!ok) return false;
    out = value;
    return true;
}

bool toBool(const QString& value, bool defaultValue = true) {
    const QString v = value.trimmed().toLower();
    if (v == "1" || v == "true" || v == "yes") return true;
    if (v == "0" || v == "false" || v == "no") return false;
    return defaultValue;
}

Role toRole(int value) { return value == static_cast<int>(Role::Admin) ? Role::Admin : Role::Employee; }
ItemType toItemType(int value) { return value == static_cast<int>(ItemType::Food) ? ItemType::Food : ItemType::Drink; }
TableStatus toTableStatus(int value) { return value == static_cast<int>(TableStatus::Occupied) ? TableStatus::Occupied : TableStatus::Empty; }
OrderStatus toOrderStatus(int value) {
    if (value == static_cast<int>(OrderStatus::Paid)) return OrderStatus::Paid;
    if (value == static_cast<int>(OrderStatus::Cancelled)) return OrderStatus::Cancelled;
    return OrderStatus::Open;
}
ShiftStatus toShiftStatus(int value) {
    switch (value) {
    case 1: return ShiftStatus::Working;
    case 2: return ShiftStatus::Completed;
    case 3: return ShiftStatus::Cancelled;
    case 4: return ShiftStatus::Absent;
    default: return ShiftStatus::Scheduled;
    }
}

QString defaultPasswordHashForOldFile(const QString& username, Role role) {
    if (role == Role::Admin) return PasswordHasher::hash("admin");
    if (username.compare("employee", Qt::CaseInsensitive) == 0) return PasswordHasher::hash("123");
    return PasswordHasher::hash("123");
}

QString record(std::initializer_list<QString> fields) {
    QStringList escaped;
    for (const auto& field : fields) escaped << encodeField(field);
    return escaped.join('|') + '\n';
}
}

FileStorage::FileStorage(QString dataDir) : m_dataDir(std::move(dataDir)) {}

bool FileStorage::loadAll(QVector<Account>& accounts,
                          QVector<StaffProfile>& staff,
                          QVector<Category>& categories,
                          QVector<MenuItem>& items,
                          QVector<CafeTable>& tables,
                          QVector<Order>& orders,
                          QVector<Payment>& payments,
                          QVector<Promotion>& promotions,
                          QVector<Invoice>& invoices,
                          QVector<Shift>& shifts,
                          QVector<InventoryRecord>& inventory) const {
    QDir dir(m_dataDir);
    if (!dir.exists()) return false;

    QVector<Account> loadedAccounts;
    for (const QString& line : readTextLines("accounts.txt")) {
        const auto p = splitRecord(line);
        int id = 0, roleValue = 0, staffId = 0;
        if (p.size() >= 6 && parseInt(p[0], id) && parseInt(p[3], roleValue) && parseInt(p[4], staffId)) {
            loadedAccounts.push_back(Account(id, p[1], p[2], toRole(roleValue), staffId, toBool(p[5])));
        } else if (p.size() >= 4 && parseInt(p[0], id) && parseInt(p[2], roleValue) && parseInt(p[3], staffId)) {
            // Tương thích file cũ v2.0: id|username|role|staffId, chưa lưu passwordHash.
            const Role role = toRole(roleValue);
            loadedAccounts.push_back(Account(id, p[1], defaultPasswordHashForOldFile(p[1], role), role, staffId, true));
        }
    }

    QVector<StaffProfile> loadedStaff;
    for (const QString& line : readTextLines("staff.txt")) {
        const auto p = splitRecord(line);
        int id = 0;
        if (p.size() >= 7 && parseInt(p[0], id)) {
            loadedStaff.push_back(StaffProfile(id, p[1], p[2], p[3], p[4], p[5], toBool(p[6])));
        } else if (p.size() >= 5 && parseInt(p[0], id)) {
            loadedStaff.push_back(StaffProfile(id, p[1], p[2], p[3], p[4], "2026-01-01", true));
        }
    }

    QVector<Category> loadedCategories;
    for (const QString& line : readTextLines("categories.txt")) {
        const auto p = splitRecord(line);
        int id = 0;
        if (p.size() >= 2 && parseInt(p[0], id)) loadedCategories.push_back(Category(id, p[1]));
    }

    QVector<MenuItem> loadedItems;
    for (const QString& line : readTextLines("menuitems.txt")) {
        const auto p = splitRecord(line);
        int id = 0, categoryId = 0, typeValue = 0;
        double price = 0.0;
        if (p.size() >= 6 && parseInt(p[0], id) && parseDouble(p[2], price)
            && parseInt(p[3], categoryId) && parseInt(p[4], typeValue)) {
            loadedItems.push_back(MenuItem(id, p[1], price, categoryId, toItemType(typeValue), toBool(p[5])));
        } else if (p.size() >= 5 && parseInt(p[0], id) && parseDouble(p[2], price) && parseInt(p[3], categoryId)) {
            loadedItems.push_back(MenuItem(id, p[1], price, categoryId, ItemType::Drink, toBool(p[4])));
        }
    }

    QVector<CafeTable> loadedTables;
    for (const QString& line : readTextLines("tables.txt")) {
        const auto p = splitRecord(line);
        int id = 0, statusValue = 0;
        if (p.size() >= 3 && parseInt(p[0], id) && parseInt(p[2], statusValue)) {
            loadedTables.push_back(CafeTable(id, p[1], toTableStatus(statusValue)));
        }
    }

    QVector<Order> loadedOrders;
    for (const QString& line : readTextLines("orders.txt")) {
        const auto p = splitRecord(line);
        int id = 0, tableId = 0, statusValue = 0;
        double totalPaid = 0.0;
        if (p.size() >= 7 && parseInt(p[0], id) && parseInt(p[1], tableId)
            && parseInt(p[4], statusValue) && parseDouble(p[6], totalPaid)) {
            Order order(id, tableId, p[2]);
            const OrderStatus status = toOrderStatus(statusValue);
            if (status == OrderStatus::Paid) order.markPaid(p[3], p[5], totalPaid);
            if (status == OrderStatus::Cancelled) order.cancel();
            loadedOrders.push_back(order);
        }
    }

    for (const QString& line : readTextLines("orderitems.txt")) {
        const auto p = splitRecord(line);
        int orderId = 0, menuItemId = 0, quantity = 0;
        double unitPrice = 0.0;
        if (p.size() < 4 || !parseInt(p[0], orderId) || !parseInt(p[1], menuItemId)
            || !parseInt(p[2], quantity) || !parseDouble(p[3], unitPrice)) continue;
        for (auto& order : loadedOrders) {
            if (order.id() == orderId) {
                order.items().push_back(OrderItem(menuItemId, quantity, unitPrice));
                break;
            }
        }
    }

    QVector<Payment> loadedPayments;
    for (const QString& line : readTextLines("payments.txt")) {
        const auto p = splitRecord(line);
        int id = 0, orderId = 0;
        double beforeDiscount = 0.0, discount = 0.0, finalAmount = 0.0;
        if (p.size() >= 8 && parseInt(p[0], id) && parseInt(p[1], orderId)
            && parseDouble(p[3], beforeDiscount) && parseDouble(p[4], discount) && parseDouble(p[5], finalAmount)) {
            // v2.4 thêm customerName ở cột 9 nhưng vẫn đọc được file cũ v2.3 chỉ có 8 cột.
            loadedPayments.push_back(Payment(id, orderId, p[2], beforeDiscount, discount,
                                             finalAmount, p[6], p[7], p.value(8)));
        }
    }

    QVector<Promotion> loadedPromotions;
    for (const QString& line : readTextLines("promotions.txt")) {
        const auto p = splitRecord(line);
        int id = 0, percent = 0;
        double minOrderValue = 0.0;
        if (p.size() >= 6 && parseInt(p[0], id) && parseInt(p[3], percent) && parseDouble(p[4], minOrderValue)) {
            loadedPromotions.push_back(Promotion(id, p[1], p[2], percent, minOrderValue, toBool(p[5])));
        } else if (p.size() >= 4 && parseInt(p[0], id) && parseInt(p[3], percent)) {
            loadedPromotions.push_back(Promotion(id, p[1], p[2], percent, 0, true));
        }
    }

    QVector<Invoice> loadedInvoices;
    for (const QString& line : readTextLines("invoices.txt")) {
        const auto p = splitRecord(line);
        int id = 0, orderId = 0, paymentId = 0;
        double total = 0.0;
        if (p.size() >= 6 && parseInt(p[0], id) && parseInt(p[1], orderId)
            && parseInt(p[2], paymentId) && parseDouble(p[5], total)) {
            loadedInvoices.push_back(Invoice(id, orderId, paymentId, p[3], p[4], total));
        }
    }

    QVector<Shift> loadedShifts;
    for (const QString& line : readTextLines("shifts.txt")) {
        const auto p = splitRecord(line);
        int id = 0, staffId = 0, statusValue = 0;
        if (p.size() >= 7 && parseInt(p[0], id) && parseInt(p[1], staffId) && parseInt(p[5], statusValue)) {
            loadedShifts.push_back(Shift(id, staffId, p[2], p[3], p[4], toShiftStatus(statusValue), p[6]));
        } else if (p.size() >= 4 && parseInt(p[0], id)) {
            QString staffIdText = p[1]; staffIdText.remove("staff=");
            const auto times = p[3].split('-');
            if (parseInt(staffIdText, staffId)) loadedShifts.push_back(Shift(id, staffId, p[2], times.value(0), times.value(1)));
        }
    }

    QVector<InventoryRecord> loadedInventory;
    for (const QString& line : readTextLines("inventory.txt")) {
        const auto p = splitRecord(line);
        int id = 0, relatedId = 0;
        double quantity = 0.0, minQuantity = 0.0;
        if (p.size() >= 6 && parseInt(p[0], id) && parseDouble(p[2], quantity)
            && parseDouble(p[4], minQuantity) && parseInt(p[5], relatedId)) {
            loadedInventory.push_back(InventoryRecord(id, p[1], quantity, p[3], minQuantity, relatedId));
        } else if (p.size() >= 3 && parseInt(p[0], id)) {
            const auto quantityParts = p[2].split(' ');
            if (parseDouble(quantityParts.value(0), quantity)) {
                loadedInventory.push_back(InventoryRecord(id, p[1], quantity, quantityParts.value(1), 1, 0));
            }
        }
    }

    if (loadedAccounts.isEmpty() || loadedStaff.isEmpty() || loadedItems.isEmpty() || loadedTables.isEmpty()) {
        return false;
    }

    accounts = loadedAccounts;
    staff = loadedStaff;
    categories = loadedCategories;
    items = loadedItems;
    tables = loadedTables;
    orders = loadedOrders;
    payments = loadedPayments;
    promotions = loadedPromotions;
    invoices = loadedInvoices;
    shifts = loadedShifts;
    inventory = loadedInventory;

    // Bàn được tính lại theo order mở để tránh file tables.txt và orders.txt lệch nhau.
    for (auto& table : tables) {
        bool hasOpenOrder = false;
        for (const auto& order : orders) {
            if (order.tableId() == table.id() && order.status() == OrderStatus::Open && !order.items().isEmpty()) {
                hasOpenOrder = true;
                break;
            }
        }
        hasOpenOrder ? table.setOccupied() : table.setEmpty();
    }

    return true;
}

bool FileStorage::saveAll(const QVector<Account>& accounts,
                          const QVector<StaffProfile>& staff,
                          const QVector<Category>& categories,
                          const QVector<MenuItem>& items,
                          const QVector<CafeTable>& tables,
                          const QVector<Order>& orders,
                          const QVector<Payment>& payments,
                          const QVector<Promotion>& promotions,
                          const QVector<Invoice>& invoices,
                          const QVector<Shift>& shifts,
                          const QVector<InventoryRecord>& inventory) const {
    QDir().mkpath(m_dataDir);

    QString text;
    for (const auto& a : accounts) {
        text += record({QString::number(a.id()), a.username(), a.passwordHash(),
                        QString::number(static_cast<int>(a.role())), QString::number(a.staffId()), boolText(a.isActive())});
    }
    if (!writeTextFile("accounts.txt", text)) return false;

    text.clear();
    for (const auto& s : staff) {
        text += record({QString::number(s.staffId()), s.username(), s.fullName(), s.phone(),
                        s.position(), s.hireDate(), boolText(s.isActive())});
    }
    if (!writeTextFile("staff.txt", text)) return false;

    text.clear();
    for (const auto& c : categories) text += record({QString::number(c.id()), c.name()});
    if (!writeTextFile("categories.txt", text)) return false;

    text.clear();
    for (const auto& i : items) {
        text += record({QString::number(i.id()), i.name(), QString::number(i.price(), 'f', 2), QString::number(i.categoryId()),
                        QString::number(static_cast<int>(i.type())), boolText(i.isAvailable())});
    }
    if (!writeTextFile("menuitems.txt", text)) return false;

    text.clear();
    for (const auto& t : tables) text += record({QString::number(t.id()), t.name(), QString::number(static_cast<int>(t.status()))});
    if (!writeTextFile("tables.txt", text)) return false;

    text.clear();
    QString orderItemsText;
    for (const auto& o : orders) {
        text += record({QString::number(o.id()), QString::number(o.tableId()), o.checkIn(), o.checkOut(),
                        QString::number(static_cast<int>(o.status())), o.promotionCode(), QString::number(o.totalPaid(), 'f', 2)});
        for (const auto& item : o.items()) {
            orderItemsText += record({QString::number(o.id()), QString::number(item.menuItemId()),
                                      QString::number(item.quantity()), QString::number(item.unitPrice(), 'f', 2)});
        }
    }
    if (!writeTextFile("orders.txt", text)) return false;
    if (!writeTextFile("orderitems.txt", orderItemsText)) return false;

    text.clear();
    for (const auto& p : payments) {
        text += record({QString::number(p.id()), QString::number(p.orderId()), p.method(), QString::number(p.beforeDiscount(), 'f', 2),
                        QString::number(p.discountAmount(), 'f', 2), QString::number(p.finalAmount(), 'f', 2),
                        p.paidAt(), p.promotionCode(), p.customerName()});
    }
    if (!writeTextFile("payments.txt", text)) return false;

    text.clear();
    for (const auto& p : promotions) {
        text += record({QString::number(p.id()), p.code(), p.name(), QString::number(p.percent()),
                        QString::number(p.minOrderValue(), 'f', 2), boolText(p.isActive())});
    }
    if (!writeTextFile("promotions.txt", text)) return false;

    text.clear();
    for (const auto& inv : invoices) {
        text += record({QString::number(inv.id()), QString::number(inv.orderId()), QString::number(inv.paymentId()),
                        inv.invoiceNo(), inv.createdAt(), QString::number(inv.total(), 'f', 2)});
    }
    if (!writeTextFile("invoices.txt", text)) return false;

    text.clear();
    for (const auto& s : shifts) {
        text += record({QString::number(s.id()), QString::number(s.staffId()), s.workDate(), s.startTime(),
                        s.endTime(), QString::number(static_cast<int>(s.status())), s.note()});
    }
    if (!writeTextFile("shifts.txt", text)) return false;

    text.clear();
    for (const auto& r : inventory) {
        text += record({QString::number(r.id()), r.name(), QString::number(r.quantity(), 'f', 2), r.unit(),
                        QString::number(r.minQuantity(), 'f', 2), QString::number(r.relatedMenuItemId())});
    }
    return writeTextFile("inventory.txt", text);
}

bool FileStorage::createBackup(const QString& backupName) const {
    QDir source(m_dataDir);
    if (!source.exists()) return false;

    const QString targetPath = m_dataDir + "/backup_" + backupName;
    QDir().mkpath(targetPath);
    QDir target(targetPath);

    const QStringList files = source.entryList(QStringList() << "*.txt", QDir::Files);
    bool ok = true;
    for (const QString& fileName : files) {
        const QString from = source.filePath(fileName);
        const QString to = target.filePath(fileName);
        QFile::remove(to);
        ok = QFile::copy(from, to) && ok;
    }
    return ok;
}

bool FileStorage::writeTextFile(const QString& fileName, const QString& content) const {
    QDir().mkpath(m_dataDir);
    QFile file(m_dataDir + "/" + fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << content;
    return true;
}

QVector<QString> FileStorage::readTextLines(const QString& fileName) const {
    QVector<QString> lines;
    QFile file(m_dataDir + "/" + fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return lines;

    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    while (!in.atEnd()) {
        const QString line = in.readLine().trimmed();
        if (!line.isEmpty()) lines.push_back(line);
    }
    return lines;
}
