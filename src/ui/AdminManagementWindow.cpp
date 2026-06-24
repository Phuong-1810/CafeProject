#include "ui/AdminManagementWindow.h"
#include "core/storage/PasswordHasher.h"
#include "core/utils/InputValidator.h"
#include <QTabWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QPushButton>
#include <QInputDialog>
#include <QMessageBox>
#include <QLabel>
#include <QDate>
#include <QDialog>
#include <QDialogButtonBox>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QTimeEdit>
#include <QTime>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QCheckBox>

namespace {
QTableWidget* makeTable(const QStringList& headers) {
    auto* table = new QTableWidget(0, headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->setDefaultSectionSize(38);
    return table;
}

QString roleText(Role role) {
    return role == Role::Admin ? "Admin" : "Employee";
}

bool showInvalidInput(QWidget* parent, const QString& value, const QString& fieldName, bool allowEmpty = false) {
    QString error;
    if (InputValidator::validateTextField(value, fieldName, &error, allowEmpty)) return false;
    QMessageBox::warning(parent, "Dữ liệu không hợp lệ", error);
    return true;
}
}

AdminManagementWindow::AdminManagementWindow(CafeSystem& system, QWidget* parent)
    : QMainWindow(parent), m_system(system) {
    setWindowTitle("Quản trị hệ thống");
    setMinimumSize(1180, 740);
    buildUi();
    refreshAll();
}

void AdminManagementWindow::buildUi() {
    auto* central = new QWidget;
    auto* root = new QVBoxLayout(central);
    root->setContentsMargins(18, 16, 18, 16);
    root->setSpacing(12);

    auto* topRow = new QHBoxLayout;
    auto* backBtn = new QPushButton("← Quay lại Dashboard");
    backBtn->setObjectName("secondaryButton");
    backBtn->setMinimumWidth(190);
    auto* title = new QLabel("QUẢN TRỊ HỆ THỐNG");
    title->setObjectName("titleLabel");
    title->setAlignment(Qt::AlignCenter);
    topRow->addWidget(backBtn, 0, Qt::AlignLeft);
    topRow->addWidget(title, 1);
    topRow->addSpacing(190);
    root->addLayout(topRow);

    m_tabs = new QTabWidget;
    m_tabs->addTab(createMenuTab(), "Menu");
    m_tabs->addTab(createTableTab(), "Bàn");
    m_tabs->addTab(createPromotionTab(), "Khuyến mãi");
    m_tabs->addTab(createStaffTab(), "Nhân viên");
    m_tabs->addTab(createShiftTab(), "Ca làm");
    m_tabs->addTab(createInventoryTab(), "Kho");
    m_tabs->addTab(createReportTab(), "Báo cáo");
    m_tabs->addTab(createBackupTab(), "Sao lưu");
    root->addWidget(m_tabs);
    setCentralWidget(central);

    connect(backBtn, &QPushButton::clicked, this, &AdminManagementWindow::returnToDashboard);
}

QWidget* AdminManagementWindow::createMenuTab() {
    auto* w = new QWidget; auto* l = new QVBoxLayout(w);
    m_menuTable = makeTable({"ID", "Tên món", "Giá", "Danh mục", "Loại", "Trạng thái"});
    l->addWidget(m_menuTable);

    auto* row = new QHBoxLayout;
    auto* add = new QPushButton("Thêm món"); add->setObjectName("successButton"); add->setMinimumWidth(150);
    auto* edit = new QPushButton("Sửa món"); edit->setMinimumWidth(150);
    auto* del = new QPushButton("Xóa món"); del->setObjectName("dangerButton"); del->setMinimumWidth(150);
    row->addWidget(add); row->addWidget(edit); row->addWidget(del); row->addStretch(); l->addLayout(row);

    connect(add, &QPushButton::clicked, this, &AdminManagementWindow::addMenuItem);
    connect(edit, &QPushButton::clicked, this, &AdminManagementWindow::editSelectedMenuItem);
    connect(del, &QPushButton::clicked, this, &AdminManagementWindow::deleteMenuItem);
    return w;
}

QWidget* AdminManagementWindow::createTableTab() {
    auto* w = new QWidget; auto* l = new QVBoxLayout(w);
    m_tableTable = makeTable({"ID", "Tên bàn", "Trạng thái"});
    l->addWidget(m_tableTable);

    auto* row = new QHBoxLayout;
    auto* add = new QPushButton("Thêm bàn"); add->setObjectName("successButton"); add->setMinimumWidth(150);
    auto* edit = new QPushButton("Sửa tên bàn"); edit->setMinimumWidth(150);
    auto* del = new QPushButton("Xóa bàn"); del->setObjectName("dangerButton"); del->setMinimumWidth(150);
    row->addWidget(add); row->addWidget(edit); row->addWidget(del); row->addStretch(); l->addLayout(row);

    connect(add, &QPushButton::clicked, this, &AdminManagementWindow::addTable);
    connect(edit, &QPushButton::clicked, this, &AdminManagementWindow::editSelectedTable);
    connect(del, &QPushButton::clicked, this, &AdminManagementWindow::deleteSelectedTable);
    return w;
}

QWidget* AdminManagementWindow::createPromotionTab() {
    auto* w = new QWidget; auto* l = new QVBoxLayout(w);
    m_promotionTable = makeTable({"ID", "Mã", "Tên", "%", "Tối thiểu", "Trạng thái"});
    l->addWidget(m_promotionTable);

    auto* row = new QHBoxLayout;
    auto* add = new QPushButton("Thêm khuyến mãi"); add->setObjectName("successButton"); add->setMinimumWidth(180);
    auto* edit = new QPushButton("Sửa khuyến mãi"); edit->setMinimumWidth(180);
    auto* del = new QPushButton("Xóa khuyến mãi"); del->setObjectName("dangerButton"); del->setMinimumWidth(180);
    row->addWidget(add); row->addWidget(edit); row->addWidget(del); row->addStretch(); l->addLayout(row);

    connect(add, &QPushButton::clicked, this, &AdminManagementWindow::addPromotion);
    connect(edit, &QPushButton::clicked, this, &AdminManagementWindow::editSelectedPromotion);
    connect(del, &QPushButton::clicked, this, &AdminManagementWindow::deleteSelectedPromotion);
    return w;
}

QWidget* AdminManagementWindow::createStaffTab() {
    auto* w = new QWidget; auto* l = new QVBoxLayout(w);
    m_staffTable = makeTable({"ID", "Username", "Họ tên", "Điện thoại", "Vị trí", "Role", "Trạng thái"});
    l->addWidget(m_staffTable);

    auto* row = new QHBoxLayout;
    auto* add = new QPushButton("Thêm nhân viên + tài khoản"); add->setObjectName("successButton"); add->setMinimumWidth(230);
    auto* edit = new QPushButton("Sửa hồ sơ"); edit->setMinimumWidth(150);
    auto* toggle = new QPushButton("Nghỉ / Làm lại"); toggle->setObjectName("secondaryButton"); toggle->setMinimumWidth(160);
    row->addWidget(add); row->addWidget(edit); row->addWidget(toggle); row->addStretch(); l->addLayout(row);

    connect(add, &QPushButton::clicked, this, &AdminManagementWindow::addStaffWithAccount);
    connect(edit, &QPushButton::clicked, this, &AdminManagementWindow::editSelectedStaff);
    connect(toggle, &QPushButton::clicked, this, &AdminManagementWindow::toggleSelectedStaffActive);
    return w;
}

QWidget* AdminManagementWindow::createShiftTab() {
    auto* w = new QWidget; auto* l = new QVBoxLayout(w);
    auto* note = new QLabel("Ca làm chỉ gán cho Employee. Admin có quyền quản lý ca nhưng không có ca làm cá nhân mặc định.");
    note->setObjectName("sectionTitle");
    l->addWidget(note);
    m_shiftTable = makeTable({"ID", "Staff ID", "Nhân viên", "Ngày", "Bắt đầu", "Kết thúc", "Trạng thái"});
    l->addWidget(m_shiftTable);

    auto* row = new QHBoxLayout;
    auto* add = new QPushButton("Tạo ca làm"); add->setObjectName("successButton"); add->setMinimumWidth(160);
    auto* edit = new QPushButton("Sửa ca làm"); edit->setMinimumWidth(150);
    auto* cancel = new QPushButton("Hủy ca"); cancel->setObjectName("secondaryButton"); cancel->setMinimumWidth(130);
    auto* del = new QPushButton("Xóa ca"); del->setObjectName("dangerButton"); del->setMinimumWidth(130);
    row->addWidget(add); row->addWidget(edit); row->addWidget(cancel); row->addWidget(del); row->addStretch();
    l->addLayout(row);

    connect(add, &QPushButton::clicked, this, &AdminManagementWindow::addShift);
    connect(edit, &QPushButton::clicked, this, &AdminManagementWindow::editSelectedShift);
    connect(cancel, &QPushButton::clicked, this, &AdminManagementWindow::cancelSelectedShift);
    connect(del, &QPushButton::clicked, this, &AdminManagementWindow::deleteSelectedShift);
    return w;
}

QWidget* AdminManagementWindow::createInventoryTab() {
    auto* w = new QWidget; auto* l = new QVBoxLayout(w);
    m_inventoryTable = makeTable({"ID", "Tên", "Số lượng", "Đơn vị", "Tối thiểu", "Cảnh báo"});
    l->addWidget(m_inventoryTable);

    auto* row = new QHBoxLayout;
    auto* add = new QPushButton("Thêm nguyên liệu"); add->setObjectName("successButton"); add->setMinimumWidth(180);
    auto* edit = new QPushButton("Sửa nguyên liệu"); edit->setMinimumWidth(170);
    auto* del = new QPushButton("Xóa nguyên liệu"); del->setObjectName("dangerButton"); del->setMinimumWidth(170);
    row->addWidget(add); row->addWidget(edit); row->addWidget(del); row->addStretch();
    l->addLayout(row);

    connect(add, &QPushButton::clicked, this, &AdminManagementWindow::addInventory);
    connect(edit, &QPushButton::clicked, this, &AdminManagementWindow::editSelectedInventory);
    connect(del, &QPushButton::clicked, this, &AdminManagementWindow::deleteSelectedInventory);
    return w;
}

QWidget* AdminManagementWindow::createReportTab() {
    auto* w = new QWidget; auto* l = new QVBoxLayout(w);
    m_reportTable = makeTable({"Chỉ số", "Giá trị"});
    l->addWidget(m_reportTable);
    auto* refresh = new QPushButton("Làm mới báo cáo"); refresh->setObjectName("secondaryButton"); refresh->setMinimumWidth(180); l->addWidget(refresh, 0, Qt::AlignLeft);
    connect(refresh, &QPushButton::clicked, this, &AdminManagementWindow::fillReports);
    return w;
}

QWidget* AdminManagementWindow::createBackupTab() {
    auto* w = new QWidget; auto* l = new QVBoxLayout(w);
    auto* label = new QLabel("Sao lưu sẽ copy các file dữ liệu hiện tại trong thư mục data/ vào data/backup_<ngày>.");
    label->setWordWrap(true);
    l->addWidget(label);
    auto* backup = new QPushButton("Tạo bản sao lưu"); backup->setObjectName("successButton"); backup->setMinimumWidth(180); l->addWidget(backup, 0, Qt::AlignLeft);
    l->addStretch();
    connect(backup, &QPushButton::clicked, this, &AdminManagementWindow::createBackup);
    return w;
}

void AdminManagementWindow::refreshAll() { fillMenu(); fillTables(); fillPromotions(); fillStaff(); fillShifts(); fillInventory(); fillReports(); }

void AdminManagementWindow::fillMenu() {
    const auto& items = m_system.menu().menuItems();
    m_menuTable->setRowCount(items.size());
    for (int r=0; r<items.size(); ++r) {
        const QString typeText = items[r].type() == ItemType::Food ? "Đồ ăn" : "Nước uống";
        m_menuTable->setItem(r,0,new QTableWidgetItem(QString::number(items[r].id())));
        m_menuTable->setItem(r,1,new QTableWidgetItem(items[r].name()));
        m_menuTable->setItem(r,2,new QTableWidgetItem(QString::number(items[r].price(), 'f', 0) + " đ"));
        m_menuTable->setItem(r,3,new QTableWidgetItem(QString::number(items[r].categoryId())));
        m_menuTable->setItem(r,4,new QTableWidgetItem(typeText));
        m_menuTable->setItem(r,5,new QTableWidgetItem(items[r].isAvailable()?"Đang bán":"Ngừng bán"));
    }
}

void AdminManagementWindow::fillTables() {
    const auto& tables = m_system.tables().tables();
    m_tableTable->setRowCount(tables.size());
    for (int r=0; r<tables.size(); ++r) {
        m_tableTable->setItem(r,0,new QTableWidgetItem(QString::number(tables[r].id())));
        m_tableTable->setItem(r,1,new QTableWidgetItem(tables[r].name()));
        m_tableTable->setItem(r,2,new QTableWidgetItem(tables[r].isEmpty()?"Trống":"Có khách"));
    }
}

void AdminManagementWindow::fillPromotions() {
    const auto& ps = m_system.promotions().promotions();
    m_promotionTable->setRowCount(ps.size());
    for (int r=0; r<ps.size(); ++r) {
        m_promotionTable->setItem(r,0,new QTableWidgetItem(QString::number(ps[r].id())));
        m_promotionTable->setItem(r,1,new QTableWidgetItem(ps[r].code()));
        m_promotionTable->setItem(r,2,new QTableWidgetItem(ps[r].name()));
        m_promotionTable->setItem(r,3,new QTableWidgetItem(QString::number(ps[r].percent())));
        m_promotionTable->setItem(r,4,new QTableWidgetItem(QString::number(ps[r].minOrderValue(), 'f', 0) + " đ"));
        m_promotionTable->setItem(r,5,new QTableWidgetItem(ps[r].isActive()?"Đang áp dụng":"Tạm tắt"));
    }
}

void AdminManagementWindow::fillStaff() {
    const auto& ss = m_system.staff().staffProfiles();
    m_staffTable->setRowCount(ss.size());
    for (int r=0; r<ss.size(); ++r) {
        const auto* acc = m_system.accounts().findByStaffId(ss[r].staffId());
        m_staffTable->setItem(r,0,new QTableWidgetItem(QString::number(ss[r].staffId())));
        m_staffTable->setItem(r,1,new QTableWidgetItem(ss[r].username()));
        m_staffTable->setItem(r,2,new QTableWidgetItem(ss[r].fullName()));
        m_staffTable->setItem(r,3,new QTableWidgetItem(ss[r].phone()));
        m_staffTable->setItem(r,4,new QTableWidgetItem(ss[r].position()));
        m_staffTable->setItem(r,5,new QTableWidgetItem(acc ? roleText(acc->role()) : "Chưa có tài khoản"));
        m_staffTable->setItem(r,6,new QTableWidgetItem(ss[r].isActive()?"Đang làm":"Nghỉ"));
    }
}

void AdminManagementWindow::fillShifts() {
    const auto& sh = m_system.shifts().shifts();
    m_shiftTable->setRowCount(sh.size());
    for (int r=0; r<sh.size(); ++r) {
        m_shiftTable->setItem(r,0,new QTableWidgetItem(QString::number(sh[r].id())));
        m_shiftTable->setItem(r,1,new QTableWidgetItem(QString::number(sh[r].staffId())));
        m_shiftTable->setItem(r,2,new QTableWidgetItem(staffName(sh[r].staffId())));
        m_shiftTable->setItem(r,3,new QTableWidgetItem(sh[r].workDate()));
        m_shiftTable->setItem(r,4,new QTableWidgetItem(sh[r].startTime()));
        m_shiftTable->setItem(r,5,new QTableWidgetItem(sh[r].endTime()));
        m_shiftTable->setItem(r,6,new QTableWidgetItem(shiftStatusText(sh[r].status())));
    }
}

void AdminManagementWindow::fillInventory() {
    const auto& rs = m_system.inventory().records();
    m_inventoryTable->setRowCount(rs.size());
    for (int r=0; r<rs.size(); ++r) {
        m_inventoryTable->setItem(r,0,new QTableWidgetItem(QString::number(rs[r].id())));
        m_inventoryTable->setItem(r,1,new QTableWidgetItem(rs[r].name()));
        m_inventoryTable->setItem(r,2,new QTableWidgetItem(QString::number(rs[r].quantity(), 'f', 1)));
        m_inventoryTable->setItem(r,3,new QTableWidgetItem(rs[r].unit()));
        m_inventoryTable->setItem(r,4,new QTableWidgetItem(QString::number(rs[r].minQuantity(), 'f', 1)));
        m_inventoryTable->setItem(r,5,new QTableWidgetItem(rs[r].isLowStock()?"Sắp hết":"Ổn"));
    }
}

void AdminManagementWindow::fillReports() {
    // Báo cáo đọc trực tiếp từ Payment vì Payment đã lưu phương thức thanh toán
    // và khách hàng. Điều này chứng minh dữ liệu thanh toán không chỉ hiển thị
    // tạm trên UI mà thật sự được ghi vào file payments.txt.
    double cash = 0.0, transfer = 0.0, ewallet = 0.0;
    QString lastPayment = "Chưa có";
    QString lastCustomer = "Khách lẻ";
    for (const auto& p : m_system.payments().payments()) {
        if (p.method() == "Tiền mặt") cash += p.finalAmount();
        else if (p.method() == "Chuyển khoản") transfer += p.finalAmount();
        else ewallet += p.finalAmount();
        lastPayment = QString("%1 | %2 | %3").arg(p.paidAt(), p.method(), QString::number(p.finalAmount(), 'f', 0) + " đ");
        lastCustomer = p.customerName().trimmed().isEmpty() ? "Khách lẻ" : p.customerName().trimmed();
    }

    m_reportTable->setRowCount(7);
    m_reportTable->setItem(0,0,new QTableWidgetItem("Tổng doanh thu"));
    m_reportTable->setItem(0,1,new QTableWidgetItem(QString::number(m_system.reports().totalRevenue(), 'f', 0) + " đ"));
    m_reportTable->setItem(1,0,new QTableWidgetItem("Số lần thanh toán"));
    m_reportTable->setItem(1,1,new QTableWidgetItem(QString::number(m_system.reports().paymentCount())));
    m_reportTable->setItem(2,0,new QTableWidgetItem("Doanh thu tiền mặt"));
    m_reportTable->setItem(2,1,new QTableWidgetItem(QString::number(cash, 'f', 0) + " đ"));
    m_reportTable->setItem(3,0,new QTableWidgetItem("Doanh thu chuyển khoản"));
    m_reportTable->setItem(3,1,new QTableWidgetItem(QString::number(transfer, 'f', 0) + " đ"));
    m_reportTable->setItem(4,0,new QTableWidgetItem("Doanh thu ví điện tử"));
    m_reportTable->setItem(4,1,new QTableWidgetItem(QString::number(ewallet, 'f', 0) + " đ"));
    m_reportTable->setItem(5,0,new QTableWidgetItem("Thanh toán gần nhất"));
    m_reportTable->setItem(5,1,new QTableWidgetItem(lastPayment));
    m_reportTable->setItem(6,0,new QTableWidgetItem("Khách gần nhất"));
    m_reportTable->setItem(6,1,new QTableWidgetItem(lastCustomer));
}

void AdminManagementWindow::addMenuItem() {
    QDialog dialog(this);
    dialog.setWindowTitle("Thêm món");
    auto* form = new QFormLayout(&dialog);

    auto* name = new QLineEdit;
    name->setPlaceholderText("Ví dụ: Cà phê đen");

    auto* price = new QDoubleSpinBox;
    price->setRange(0, 10000000);
    price->setDecimals(0);
    price->setSingleStep(1000);
    price->setValue(20000);

    auto* category = new QComboBox;
    for (const auto& c : m_system.menu().categories()) {
        category->addItem(QString("%1 - %2").arg(c.id()).arg(c.name()), c.id());
    }
    if (category->count() == 0) category->addItem("1 - Mặc định", 1);

    auto* type = new QComboBox;
    type->addItem("Nước uống", static_cast<int>(ItemType::Drink));
    type->addItem("Đồ ăn", static_cast<int>(ItemType::Food));

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Thêm");
    buttons->button(QDialogButtonBox::Cancel)->setText("Hủy");

    form->addRow("Tên món:", name);
    form->addRow("Giá:", price);
    form->addRow("Danh mục:", category);
    form->addRow("Loại:", type);
    form->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) return;
    if (showInvalidInput(this, name->text(), "Tên món")) return;

    // Món được thêm thông qua MenuManager để giữ đúng phân tầng:
    // UI chỉ nhận input, Manager mới thay đổi danh sách domain object.
    m_system.menu().addMenuItem(name->text().trimmed(), price->value(),
                                category->currentData().toInt(),
                                static_cast<ItemType>(type->currentData().toInt()));
    m_system.saveAll();
    fillMenu();
}

void AdminManagementWindow::editSelectedMenuItem() {
    const int itemId = selectedId(m_menuTable);
    if (itemId <= 0) { QMessageBox::warning(this, "Chưa chọn", "Vui lòng chọn món cần sửa."); return; }
    auto* item = m_system.menu().findItemById(itemId);
    if (!item) return;

    QDialog dialog(this);
    dialog.setWindowTitle("Sửa món");
    auto* form = new QFormLayout(&dialog);

    auto* name = new QLineEdit(item->name());

    auto* price = new QDoubleSpinBox;
    price->setRange(0, 10000000);
    price->setDecimals(0);
    price->setSingleStep(1000);
    price->setValue(item->price());

    auto* category = new QComboBox;
    for (const auto& c : m_system.menu().categories()) {
        category->addItem(QString("%1 - %2").arg(c.id()).arg(c.name()), c.id());
    }
    int categoryIndex = category->findData(item->categoryId());
    if (categoryIndex >= 0) category->setCurrentIndex(categoryIndex);

    auto* type = new QComboBox;
    type->addItem("Nước uống", static_cast<int>(ItemType::Drink));
    type->addItem("Đồ ăn", static_cast<int>(ItemType::Food));
    int typeIndex = type->findData(static_cast<int>(item->type()));
    if (typeIndex >= 0) type->setCurrentIndex(typeIndex);

    auto* available = new QComboBox;
    available->addItem("Đang bán", true);
    available->addItem("Ngừng bán", false);
    available->setCurrentIndex(item->isAvailable() ? 0 : 1);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Lưu");
    buttons->button(QDialogButtonBox::Cancel)->setText("Hủy");

    form->addRow("Tên món:", name);
    form->addRow("Giá:", price);
    form->addRow("Danh mục:", category);
    form->addRow("Loại:", type);
    form->addRow("Trạng thái:", available);
    form->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) return;
    if (showInvalidInput(this, name->text(), "Tên món")) return;

    m_system.menu().updateMenuItem(itemId, name->text().trimmed(), price->value(),
                                   category->currentData().toInt(),
                                   static_cast<ItemType>(type->currentData().toInt()),
                                   available->currentData().toBool());
    m_system.saveAll();
    fillMenu();
}

void AdminManagementWindow::deleteMenuItem() {
    const int id = selectedId(m_menuTable);
    if (id <= 0) { QMessageBox::warning(this, "Chưa chọn", "Vui lòng chọn món cần xóa."); return; }
    if (QMessageBox::question(this, "Xóa món", "Bạn chắc chắn muốn xóa món này khỏi menu?") != QMessageBox::Yes) return;
    m_system.menu().deleteMenuItem(id);
    m_system.saveAll();
    fillMenu();
}

void AdminManagementWindow::addTable() {
    bool ok = false;
    const QString name = QInputDialog::getText(this, "Thêm bàn", "Tên bàn:", QLineEdit::Normal, "", &ok);
    if (!ok) return;
    if (showInvalidInput(this, name, "Tên bàn")) return;

    m_system.tables().addTable(name.trimmed());
    m_system.saveAll();
    fillTables();
}

void AdminManagementWindow::editSelectedTable() {
    const int tableId = selectedId(m_tableTable);
    if (tableId <= 0) { QMessageBox::warning(this, "Chưa chọn", "Vui lòng chọn bàn cần sửa."); return; }
    auto* table = m_system.tables().findById(tableId);
    if (!table) return;

    bool ok = false;
    const QString name = QInputDialog::getText(this, "Sửa tên bàn", "Tên bàn:",
                                               QLineEdit::Normal, table->name(), &ok);
    if (!ok) return;
    if (showInvalidInput(this, name, "Tên bàn")) return;

    // Chỉ sửa tên bàn, không sửa trạng thái thủ công. Trạng thái Có khách/Trống
    // phải đi theo order mở để tránh Admin sửa sai làm lệch dữ liệu bán hàng.
    m_system.tables().updateTableName(tableId, name.trimmed());
    m_system.saveAll();
    fillTables();
}

void AdminManagementWindow::deleteSelectedTable() {
    const int tableId = selectedId(m_tableTable);
    if (tableId <= 0) { QMessageBox::warning(this, "Chưa chọn", "Vui lòng chọn bàn cần xóa."); return; }
    if (tableHasOpenOrder(tableId)) {
        QMessageBox::warning(this, "Không thể xóa", "Bàn này đang có order mở. Hãy thanh toán hoặc xóa món trước khi xóa bàn.");
        return;
    }
    if (QMessageBox::question(this, "Xóa bàn", "Bạn chắc chắn muốn xóa bàn này?") != QMessageBox::Yes) return;

    m_system.tables().deleteTable(tableId);
    m_system.saveAll();
    fillTables();
}

void AdminManagementWindow::addPromotion() {
    QDialog dialog(this);
    dialog.setWindowTitle("Thêm khuyến mãi");
    auto* form = new QFormLayout(&dialog);

    auto* code = new QLineEdit;
    code->setPlaceholderText("Ví dụ: SALE10");
    auto* name = new QLineEdit;
    name->setPlaceholderText("Tên chương trình khuyến mãi");
    auto* percent = new QSpinBox;
    percent->setRange(1, 90);
    percent->setValue(10);
    auto* min = new QDoubleSpinBox;
    min->setRange(0, 100000000);
    min->setDecimals(0);
    min->setSingleStep(10000);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Thêm");
    buttons->button(QDialogButtonBox::Cancel)->setText("Hủy");

    form->addRow("Mã:", code);
    form->addRow("Tên:", name);
    form->addRow("% giảm:", percent);
    form->addRow("Đơn tối thiểu:", min);
    form->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) return;
    if (showInvalidInput(this, code->text(), "Mã khuyến mãi")) return;
    if (showInvalidInput(this, name->text(), "Tên khuyến mãi")) return;

    if (!m_system.promotions().addPromotion(code->text().trimmed(), name->text().trimmed(), percent->value(), min->value())) {
        QMessageBox::warning(this, "Trùng mã", "Mã khuyến mãi đã tồn tại.");
        return;
    }

    m_system.saveAll();
    fillPromotions();
}

void AdminManagementWindow::editSelectedPromotion() {
    const int promoId = selectedId(m_promotionTable);
    if (promoId <= 0) { QMessageBox::warning(this, "Chưa chọn", "Vui lòng chọn khuyến mãi cần sửa."); return; }
    auto* promo = m_system.promotions().findById(promoId);
    if (!promo) return;

    QDialog dialog(this);
    dialog.setWindowTitle("Sửa khuyến mãi");
    auto* form = new QFormLayout(&dialog);

    auto* code = new QLineEdit(promo->code());
    auto* name = new QLineEdit(promo->name());
    auto* percent = new QSpinBox;
    percent->setRange(1, 90);
    percent->setValue(promo->percent());
    auto* min = new QDoubleSpinBox;
    min->setRange(0, 100000000);
    min->setDecimals(0);
    min->setSingleStep(10000);
    min->setValue(promo->minOrderValue());
    auto* active = new QComboBox;
    active->addItem("Đang áp dụng", true);
    active->addItem("Tạm tắt", false);
    active->setCurrentIndex(promo->isActive() ? 0 : 1);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Lưu");
    buttons->button(QDialogButtonBox::Cancel)->setText("Hủy");

    form->addRow("Mã:", code);
    form->addRow("Tên:", name);
    form->addRow("% giảm:", percent);
    form->addRow("Đơn tối thiểu:", min);
    form->addRow("Trạng thái:", active);
    form->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) return;
    if (showInvalidInput(this, code->text(), "Mã khuyến mãi")) return;
    if (showInvalidInput(this, name->text(), "Tên khuyến mãi")) return;

    if (!m_system.promotions().updatePromotion(promoId, code->text().trimmed(), name->text().trimmed(),
                                               percent->value(), min->value(), active->currentData().toBool())) {
        QMessageBox::warning(this, "Trùng mã", "Mã khuyến mãi đã tồn tại hoặc không thể cập nhật.");
        return;
    }

    m_system.saveAll();
    fillPromotions();
}

void AdminManagementWindow::deleteSelectedPromotion() {
    const int promoId = selectedId(m_promotionTable);
    if (promoId <= 0) { QMessageBox::warning(this, "Chưa chọn", "Vui lòng chọn khuyến mãi cần xóa."); return; }
    if (QMessageBox::question(this, "Xóa khuyến mãi", "Bạn chắc chắn muốn xóa khuyến mãi này?") != QMessageBox::Yes) return;

    m_system.promotions().deletePromotion(promoId);
    m_system.saveAll();
    fillPromotions();
}

void AdminManagementWindow::addStaffWithAccount() {
    QDialog dialog(this);
    dialog.setWindowTitle("Thêm nhân viên và tài khoản đăng nhập");
    auto* form = new QFormLayout(&dialog);

    auto* username = new QLineEdit; username->setPlaceholderText("Ví dụ: staff4");
    auto* password = new QLineEdit; password->setEchoMode(QLineEdit::Password); password->setPlaceholderText("Mật khẩu đăng nhập");
    auto* fullName = new QLineEdit; fullName->setPlaceholderText("Họ tên nhân viên");
    auto* phone = new QLineEdit; phone->setPlaceholderText("Số điện thoại");
    auto* position = new QLineEdit; position->setText("Employee");

    form->addRow("Username:", username);
    form->addRow("Mật khẩu:", password);
    form->addRow("Họ tên:", fullName);
    form->addRow("Điện thoại:", phone);
    form->addRow("Vị trí:", position);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Lưu");
    buttons->button(QDialogButtonBox::Cancel)->setText("Hủy");
    form->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) return;

    const QString u = username->text().trimmed();
    const QString p = password->text();
    const QString n = fullName->text().trimmed();
    const QString ph = phone->text().trimmed();
    const QString pos = position->text().trimmed().isEmpty() ? "Employee" : position->text().trimmed();

    QString error;
    if (!InputValidator::validateUsername(u, &error)) {
        QMessageBox::warning(this, "Dữ liệu không hợp lệ", error);
        return;
    }
    if (p.isEmpty()) {
        QMessageBox::warning(this, "Thiếu dữ liệu", "Mật khẩu không được bỏ trống.");
        return;
    }
    if (showInvalidInput(this, n, "Họ tên")) return;
    if (showInvalidInput(this, ph, "Điện thoại", true)) return;
    if (showInvalidInput(this, pos, "Vị trí")) return;

    if (m_system.accounts().findByUsername(u)) {
        QMessageBox::warning(this, "Trùng username", "Username này đã tồn tại.");
        return;
    }

    const int staffId = m_system.staff().nextStaffId();
    const int accountId = m_system.accounts().nextAccountId();
    StaffProfile staff(staffId, u, n, ph, pos, QDate::currentDate().toString("yyyy-MM-dd"));
    Account account(accountId, u, PasswordHasher::hash(p), Role::Employee, staffId, true);

    if (!m_system.staff().addStaff(staff) || !m_system.accounts().addAccount(account)) {
        QMessageBox::warning(this, "Lỗi", "Không thể tạo nhân viên hoặc tài khoản.");
        return;
    }

    m_system.saveAll();
    fillStaff();
    QMessageBox::information(this, "Thành công", "Đã tạo nhân viên và tài khoản đăng nhập.");
}

void AdminManagementWindow::editSelectedStaff() {
    const int staffId = selectedId(m_staffTable);
    if (staffId <= 0) { QMessageBox::warning(this, "Chưa chọn", "Vui lòng chọn nhân viên cần sửa."); return; }
    auto* staff = m_system.staff().findById(staffId);
    if (!staff) return;

    QDialog dialog(this);
    dialog.setWindowTitle("Sửa hồ sơ nhân viên");
    auto* form = new QFormLayout(&dialog);

    auto* fullName = new QLineEdit(staff->fullName());
    auto* phone = new QLineEdit(staff->phone());
    auto* position = new QLineEdit(staff->position());

    form->addRow("Họ tên:", fullName);
    form->addRow("Điện thoại:", phone);
    form->addRow("Vị trí:", position);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Lưu");
    buttons->button(QDialogButtonBox::Cancel)->setText("Hủy");
    form->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) return;

    if (showInvalidInput(this, fullName->text(), "Họ tên")) return;
    if (showInvalidInput(this, phone->text(), "Điện thoại", true)) return;
    if (showInvalidInput(this, position->text(), "Vị trí")) return;

    m_system.staff().updateStaff(staffId, fullName->text().trimmed(), phone->text().trimmed(), position->text().trimmed());
    m_system.saveAll();
    fillStaff();
}

void AdminManagementWindow::toggleSelectedStaffActive() {
    const int staffId = selectedId(m_staffTable);
    if (staffId <= 0) { QMessageBox::warning(this, "Chưa chọn", "Vui lòng chọn nhân viên."); return; }
    auto* staff = m_system.staff().findById(staffId);
    auto* acc = m_system.accounts().findByStaffId(staffId);
    if (!staff) return;
    if (staff->isActive()) {
        m_system.staff().deactivateStaff(staffId);
        if (acc) acc->setActive(false);
    } else {
        m_system.staff().activateStaff(staffId);
        if (acc) acc->setActive(true);
    }
    m_system.saveAll();
    fillStaff();
}

void AdminManagementWindow::addInventory() {
    bool ok = false;
    const QString name = QInputDialog::getText(this, "Thêm nguyên liệu", "Tên:", QLineEdit::Normal, "", &ok);
    if (!ok) return;
    if (showInvalidInput(this, name, "Tên nguyên liệu")) return;

    const double qty = QInputDialog::getDouble(this, "Thêm nguyên liệu", "Số lượng:", 1, 0, 100000, 1, &ok);
    if (!ok) return;

    const QString unit = QInputDialog::getText(this, "Thêm nguyên liệu", "Đơn vị:", QLineEdit::Normal, "đơn vị", &ok);
    if (!ok) return;
    if (showInvalidInput(this, unit, "Đơn vị")) return;

    const double min = QInputDialog::getDouble(this, "Thêm nguyên liệu", "Tối thiểu cảnh báo:", 1, 0, 100000, 1, &ok);
    if (!ok) return;

    m_system.inventory().addRecord(name.trimmed(), qty, unit.trimmed(), min);
    m_system.saveAll();
    fillInventory();
}


void AdminManagementWindow::editSelectedInventory() {
    const int id = selectedId(m_inventoryTable);
    if (id <= 0) { QMessageBox::warning(this, "Chưa chọn", "Vui lòng chọn nguyên liệu cần sửa."); return; }
    auto* record = m_system.inventory().findRecordById(id);
    if (!record) return;

    QDialog dialog(this);
    dialog.setWindowTitle("Sửa nguyên liệu");
    auto* form = new QFormLayout(&dialog);

    auto* name = new QLineEdit(record->name());
    auto* quantity = new QDoubleSpinBox; quantity->setRange(0, 1000000); quantity->setDecimals(2); quantity->setValue(record->quantity());
    auto* unit = new QLineEdit(record->unit());
    auto* minQty = new QDoubleSpinBox; minQty->setRange(0, 1000000); minQty->setDecimals(2); minQty->setValue(record->minQuantity());

    form->addRow("Tên:", name);
    form->addRow("Số lượng:", quantity);
    form->addRow("Đơn vị:", unit);
    form->addRow("Tối thiểu cảnh báo:", minQty);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Lưu");
    buttons->button(QDialogButtonBox::Cancel)->setText("Hủy");
    form->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) return;
    if (showInvalidInput(this, name->text(), "Tên nguyên liệu")) return;
    if (showInvalidInput(this, unit->text(), "Đơn vị")) return;

    // Sửa nguyên liệu dùng manager để không thay trực tiếp vào bảng UI.
    m_system.inventory().updateRecord(id, name->text().trimmed(), quantity->value(), unit->text().trimmed(), minQty->value());
    m_system.saveAll();
    fillInventory();
}

void AdminManagementWindow::deleteSelectedInventory() {
    const int id = selectedId(m_inventoryTable);
    if (id <= 0) { QMessageBox::warning(this, "Chưa chọn", "Vui lòng chọn nguyên liệu cần xóa."); return; }
    if (QMessageBox::question(this, "Xóa nguyên liệu", "Bạn chắc chắn muốn xóa nguyên liệu này?") != QMessageBox::Yes) return;

    m_system.inventory().deleteRecord(id);
    m_system.saveAll();
    fillInventory();
}

void AdminManagementWindow::addShift() {
    QDialog dialog(this);
    dialog.setWindowTitle("Tạo ca làm cho Employee");
    auto* form = new QFormLayout(&dialog);

    auto* staffCombo = new QComboBox;
    for (const auto& staff : m_system.staff().staffProfiles()) {
        if (staff.isActive() && isEmployeeStaff(staff.staffId())) {
            staffCombo->addItem(QString("%1 - %2").arg(staff.staffId()).arg(staff.fullName()), staff.staffId());
        }
    }
    if (staffCombo->count() == 0) {
        QMessageBox::warning(this, "Chưa có Employee", "Hiện chưa có nhân viên Employee để gán ca.");
        return;
    }

    auto* date = new QDateEdit(QDate::currentDate()); date->setCalendarPopup(true); date->setDisplayFormat("yyyy-MM-dd");
    auto* start = new QTimeEdit; start->setDisplayFormat("HH:mm"); start->setTime(QTime(8,0));
    auto* end = new QTimeEdit; end->setDisplayFormat("HH:mm"); end->setTime(QTime(12,0));

    form->addRow("Nhân viên:", staffCombo);
    form->addRow("Ngày:", date);
    form->addRow("Bắt đầu:", start);
    form->addRow("Kết thúc:", end);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Tạo ca");
    buttons->button(QDialogButtonBox::Cancel)->setText("Hủy");
    form->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) return;
    if (start->time() >= end->time()) {
        QMessageBox::warning(this, "Sai thời gian", "Giờ bắt đầu phải nhỏ hơn giờ kết thúc.");
        return;
    }

    const int staffId = staffCombo->currentData().toInt();
    m_system.shifts().createShift(staffId, date->date().toString("yyyy-MM-dd"), start->time().toString("HH:mm"), end->time().toString("HH:mm"));
    m_system.saveAll();
    fillShifts();
}


void AdminManagementWindow::editSelectedShift() {
    const int shiftId = selectedId(m_shiftTable);
    if (shiftId <= 0) { QMessageBox::warning(this, "Chưa chọn", "Vui lòng chọn ca làm cần sửa."); return; }
    auto* shift = m_system.shifts().findShiftById(shiftId);
    if (!shift) return;

    QDialog dialog(this);
    dialog.setWindowTitle("Sửa ca làm");
    auto* form = new QFormLayout(&dialog);

    auto* staffCombo = new QComboBox;
    for (const auto& staff : m_system.staff().staffProfiles()) {
        if (staff.isActive() && isEmployeeStaff(staff.staffId())) {
            staffCombo->addItem(QString("%1 - %2").arg(staff.staffId()).arg(staff.fullName()), staff.staffId());
        }
    }
    const int staffIndex = staffCombo->findData(shift->staffId());
    if (staffIndex >= 0) staffCombo->setCurrentIndex(staffIndex);

    auto* date = new QDateEdit(QDate::fromString(shift->workDate(), "yyyy-MM-dd"));
    if (!date->date().isValid()) date->setDate(QDate::currentDate());
    date->setCalendarPopup(true);
    date->setDisplayFormat("yyyy-MM-dd");

    auto* start = new QTimeEdit(QTime::fromString(shift->startTime(), "HH:mm"));
    if (!start->time().isValid()) start->setTime(QTime(8,0));
    start->setDisplayFormat("HH:mm");

    auto* end = new QTimeEdit(QTime::fromString(shift->endTime(), "HH:mm"));
    if (!end->time().isValid()) end->setTime(QTime(12,0));
    end->setDisplayFormat("HH:mm");

    auto* status = new QComboBox;
    status->addItem("Đã xếp lịch", static_cast<int>(ShiftStatus::Scheduled));
    status->addItem("Đang làm", static_cast<int>(ShiftStatus::Working));
    status->addItem("Hoàn thành", static_cast<int>(ShiftStatus::Completed));
    status->addItem("Đã hủy", static_cast<int>(ShiftStatus::Cancelled));
    status->addItem("Vắng", static_cast<int>(ShiftStatus::Absent));
    const int statusIndex = status->findData(static_cast<int>(shift->status()));
    if (statusIndex >= 0) status->setCurrentIndex(statusIndex);

    form->addRow("Nhân viên:", staffCombo);
    form->addRow("Ngày:", date);
    form->addRow("Bắt đầu:", start);
    form->addRow("Kết thúc:", end);
    form->addRow("Trạng thái:", status);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText("Lưu");
    buttons->button(QDialogButtonBox::Cancel)->setText("Hủy");
    form->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) return;
    if (start->time() >= end->time()) {
        QMessageBox::warning(this, "Sai thời gian", "Giờ bắt đầu phải nhỏ hơn giờ kết thúc.");
        return;
    }

    m_system.shifts().updateShift(shiftId,
                                  staffCombo->currentData().toInt(),
                                  date->date().toString("yyyy-MM-dd"),
                                  start->time().toString("HH:mm"),
                                  end->time().toString("HH:mm"),
                                  static_cast<ShiftStatus>(status->currentData().toInt()));
    m_system.saveAll();
    fillShifts();
}

void AdminManagementWindow::cancelSelectedShift() {
    const int shiftId = selectedId(m_shiftTable);
    if (shiftId <= 0) { QMessageBox::warning(this, "Chưa chọn", "Vui lòng chọn ca làm cần hủy."); return; }
    m_system.shifts().cancelShift(shiftId);
    m_system.saveAll();
    fillShifts();
}

void AdminManagementWindow::deleteSelectedShift() {
    const int shiftId = selectedId(m_shiftTable);
    if (shiftId <= 0) { QMessageBox::warning(this, "Chưa chọn", "Vui lòng chọn ca làm cần xóa."); return; }
    if (QMessageBox::question(this, "Xóa ca làm", "Bạn chắc chắn muốn xóa ca làm này khỏi danh sách?") != QMessageBox::Yes) return;

    m_system.shifts().deleteShift(shiftId);
    m_system.saveAll();
    fillShifts();
}

void AdminManagementWindow::createBackup() {
    m_system.saveAll();
    const QString name = QDate::currentDate().toString("yyyyMMdd");
    if (m_system.backups().createBackup(name)) QMessageBox::information(this,"Sao lưu","Đã tạo backup: data/backup_"+name);
    else QMessageBox::warning(this,"Sao lưu thất bại","Không thể tạo backup. Hãy kiểm tra thư mục data.");
}

void AdminManagementWindow::returnToDashboard() {
    m_system.saveAll();
    close();
}

int AdminManagementWindow::selectedId(QTableWidget* table) const {
    if (!table || table->currentRow() < 0 || !table->item(table->currentRow(), 0)) return 0;
    return table->item(table->currentRow(), 0)->text().toInt();
}

QString AdminManagementWindow::staffName(int staffId) const {
    if (const auto* staff = m_system.staff().findById(staffId)) return staff->fullName();
    return "Không rõ";
}

QString AdminManagementWindow::shiftStatusText(ShiftStatus status) const {
    switch (status) {
    case ShiftStatus::Working: return "Đang làm";
    case ShiftStatus::Completed: return "Hoàn thành";
    case ShiftStatus::Cancelled: return "Đã hủy";
    case ShiftStatus::Absent: return "Vắng";
    default: return "Đã xếp lịch";
    }
}

bool AdminManagementWindow::isEmployeeStaff(int staffId) const {
    const auto* acc = m_system.accounts().findByStaffId(staffId);
    return acc && acc->role() == Role::Employee && acc->isActive();
}

bool AdminManagementWindow::tableHasOpenOrder(int tableId) const {
    // Không cho xóa bàn còn order mở để tránh dữ liệu mồ côi:
    // Order vẫn trỏ tới tableId nhưng table đã bị xóa khỏi danh sách bàn.
    for (const auto& order : m_system.orders().orders()) {
        if (order.tableId() == tableId && order.status() == OrderStatus::Open && !order.items().isEmpty()) {
            return true;
        }
    }
    return false;
}
