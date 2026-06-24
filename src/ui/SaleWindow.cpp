#include "ui/SaleWindow.h"
#include <QTableWidget>
#include <QHeaderView>
#include <QGroupBox>
#include <QSpinBox>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSplitter>
#include <QSignalBlocker>
#include <QLineEdit>
#include "core/utils/InputValidator.h"
#include <QDir>
#include <QFile>
#include <QTextStream>
namespace {
QTableWidget* makeSaleTable(const QStringList& headers) {
    auto* table = new QTableWidget(0, headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->setVisible(true);
    table->verticalHeader()->setDefaultSectionSize(38);
    table->horizontalHeader()->setStretchLastSection(true);
    return table;
}
}

SaleWindow::SaleWindow(CafeSystem& system, int staffId, QWidget* parent)
    : QMainWindow(parent), m_system(system), m_staffId(staffId) {
    setWindowTitle("Bán hàng / Đặt món");
    setMinimumSize(1280, 760);
    buildUi();
    refreshTables();
    refreshMenu();
    refreshOrder();
}

void SaleWindow::buildUi() {
    auto* central = new QWidget;
    auto* root = new QVBoxLayout(central);
    root->setContentsMargins(18, 16, 18, 16);
    root->setSpacing(14);

    auto* topRow = new QHBoxLayout;
    auto* backBtn = new QPushButton("← Quay lại Dashboard");
    backBtn->setObjectName("secondaryButton");
    backBtn->setMinimumWidth(190);
    auto* title = new QLabel("BÁN HÀNG / ĐẶT MÓN");
    title->setObjectName("titleLabel");
    title->setAlignment(Qt::AlignCenter);
    topRow->addWidget(backBtn, 0, Qt::AlignLeft);
    topRow->addWidget(title, 1);
    topRow->addSpacing(190);
    root->addLayout(topRow);

    auto* splitter = new QSplitter(Qt::Horizontal);

    auto* tableBox = new QGroupBox("Danh sách bàn");
    auto* tableLayout = new QVBoxLayout(tableBox);
    m_selectedTableLabel = new QLabel("Bàn đang chọn: chưa chọn");
    m_selectedTableLabel->setObjectName("sectionTitle");
    tableLayout->addWidget(m_selectedTableLabel);
    m_tableList = makeSaleTable({"ID", "Tên bàn", "Trạng thái"});
    m_tableList->setColumnWidth(0, 55);
    m_tableList->setColumnWidth(1, 120);
    m_tableList->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    m_tableList->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_tableList->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    tableLayout->addWidget(m_tableList);
    splitter->addWidget(tableBox);

    auto* menuBox = new QGroupBox("Menu món");
    auto* menuLayout = new QVBoxLayout(menuBox);
    m_selectedMenuLabel = new QLabel("Món đang chọn: chưa chọn");
    m_selectedMenuLabel->setObjectName("sectionTitle");
    menuLayout->addWidget(m_selectedMenuLabel);
    m_menuList = makeSaleTable({"ID", "Tên món", "Giá"});
    m_menuList->setColumnWidth(0, 55);
    m_menuList->setColumnWidth(2, 110);
    m_menuList->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    m_menuList->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_menuList->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    menuLayout->addWidget(m_menuList);

    auto* menuInput = new QHBoxLayout;
    menuInput->addWidget(new QLabel("Số lượng:"));
    m_quantitySpin = new QSpinBox;
    m_quantitySpin->setMinimum(1);
    m_quantitySpin->setMaximum(99);
    m_quantitySpin->setValue(1);
    m_quantitySpin->setMinimumWidth(105);
    menuInput->addWidget(m_quantitySpin);
    auto* addBtn = new QPushButton("Thêm món");
    addBtn->setObjectName("successButton");
    addBtn->setMinimumWidth(170);
    auto* clearBtn = new QPushButton("Xóa nhập");
    clearBtn->setObjectName("secondaryButton");
    clearBtn->setMinimumWidth(150);
    menuInput->addWidget(addBtn);
    menuInput->addWidget(clearBtn);
    menuLayout->addLayout(menuInput);
    splitter->addWidget(menuBox);

    auto* orderBox = new QGroupBox("Order hiện tại");
    auto* orderLayout = new QVBoxLayout(orderBox);
    m_orderList = makeSaleTable({"ID", "Món", "SL", "Thành tiền"});
    m_orderList->setColumnWidth(0, 55);
    m_orderList->setColumnWidth(2, 60);
    m_orderList->setColumnWidth(3, 120);
    m_orderList->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    m_orderList->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_orderList->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    m_orderList->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    orderLayout->addWidget(m_orderList);

    m_totalLabel = new QLabel("Tổng: 0 đ");
    m_discountLabel = new QLabel("Giảm: 0 đ");
    m_finalLabel = new QLabel("Thanh toán: 0 đ");
    m_finalLabel->setObjectName("sectionTitle");
    orderLayout->addWidget(m_totalLabel);
    orderLayout->addWidget(m_discountLabel);
    orderLayout->addWidget(m_finalLabel);

    auto* promoRow = new QHBoxLayout;
    promoRow->addWidget(new QLabel("Mã KM:"));
    m_promotionCombo = new QComboBox;
    m_promotionCombo->setMinimumHeight(42);
    m_promotionCombo->setToolTip("Chọn mã khuyến mãi đang có trong hệ thống");
    promoRow->addWidget(m_promotionCombo);
    orderLayout->addLayout(promoRow);

    auto* customerRow = new QHBoxLayout;
    customerRow->addWidget(new QLabel("Khách hàng:"));
    m_customerNameEdit = new QLineEdit;
    m_customerNameEdit->setPlaceholderText("Khách lẻ nếu bỏ trống");
    m_customerNameEdit->setMinimumHeight(42);
    customerRow->addWidget(m_customerNameEdit);
    orderLayout->addLayout(customerRow);

    auto* methodRow = new QHBoxLayout;
    methodRow->addWidget(new QLabel("Thanh toán:"));
    m_paymentMethodCombo = new QComboBox;
    m_paymentMethodCombo->addItems({"Tiền mặt", "Chuyển khoản", "Ví điện tử"});
    methodRow->addWidget(m_paymentMethodCombo);
    orderLayout->addLayout(methodRow);

    auto* orderButtons = new QHBoxLayout;
    auto* payBtn = new QPushButton("Thanh toán");
    payBtn->setObjectName("successButton");
    payBtn->setMinimumWidth(160);
    auto* removeBtn = new QPushButton("Xóa món");
    removeBtn->setObjectName("dangerButton");
    removeBtn->setMinimumWidth(150);
    orderButtons->addWidget(payBtn);
    orderButtons->addWidget(removeBtn);
    orderLayout->addLayout(orderButtons);
    splitter->addWidget(orderBox);

    splitter->setSizes({330, 560, 430});
    root->addWidget(splitter);
    setCentralWidget(central);

    connect(backBtn, &QPushButton::clicked, this, &SaleWindow::returnToDashboard);
    connect(m_tableList, &QTableWidget::itemSelectionChanged, this, &SaleWindow::onTableSelected);
    connect(m_menuList, &QTableWidget::itemSelectionChanged, this, &SaleWindow::onMenuSelected);
    connect(addBtn, &QPushButton::clicked, this, &SaleWindow::addItemToOrder);
    connect(clearBtn, &QPushButton::clicked, this, &SaleWindow::clearInput);
    connect(removeBtn, &QPushButton::clicked, this, &SaleWindow::removeSelectedOrderItem);
    connect(payBtn, &QPushButton::clicked, this, &SaleWindow::checkout);
    connect(m_promotionCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int) { refreshOrder(); });
    refreshPromotionCodes();
}

void SaleWindow::refreshTables() {
    const int previous = selectedTableId();
    QSignalBlocker blocker(m_tableList);
    const auto& tables = m_system.tables().tables();
    m_tableList->setRowCount(tables.size());
    for (int r = 0; r < tables.size(); ++r) {
        m_tableList->setItem(r, 0, new QTableWidgetItem(QString::number(tables[r].id())));
        m_tableList->setItem(r, 1, new QTableWidgetItem(tables[r].name()));
        m_tableList->setItem(r, 2, new QTableWidgetItem(tables[r].isEmpty() ? "Trống" : "Có khách"));
    }
    restoreSelection(m_tableList, previous);
}

void SaleWindow::refreshMenu() {
    const int previous = selectedMenuItemId();
    QSignalBlocker blocker(m_menuList);
    const auto items = m_system.menu().availableItems();
    m_menuList->setRowCount(items.size());
    for (int r = 0; r < items.size(); ++r) {
        m_menuList->setItem(r, 0, new QTableWidgetItem(QString::number(items[r].id())));
        m_menuList->setItem(r, 1, new QTableWidgetItem(items[r].name()));
        m_menuList->setItem(r, 2, new QTableWidgetItem(money(items[r].price())));
    }
    restoreSelection(m_menuList, previous);
}

void SaleWindow::refreshPromotionCodes() {
    if (!m_promotionCombo) return;

    const QString selectedCode = currentPromotionCode();
    QSignalBlocker blocker(m_promotionCombo);
    m_promotionCombo->clear();
    m_promotionCombo->addItem("Không áp dụng khuyến mãi", QString{});

    for (const auto& promotion : m_system.promotions().promotions()) {
        if (!promotion.isActive()) continue;

        const QString display = QString("%1 - Giảm %2% | Tối thiểu %3")
            .arg(promotion.code())
            .arg(promotion.percent())
            .arg(money(promotion.minOrderValue()));
        m_promotionCombo->addItem(display, promotion.code());
    }

    const int previousIndex = m_promotionCombo->findData(selectedCode);
    if (previousIndex >= 0) m_promotionCombo->setCurrentIndex(previousIndex);
}

void SaleWindow::refreshOrder() {
    // Mã khuyến mãi có thể vừa được Admin thêm/xóa ở cửa sổ quản trị, nên
    // trước khi tính tiền cần bảo đảm combobox đang chứa danh sách mới nhất.
    refreshPromotionCodes();
    const int tableId = selectedTableId();
    m_orderList->setRowCount(0);

    QString selectedTable = "chưa chọn";
    for (const auto& table : m_system.tables().tables()) {
        if (table.id() == tableId) { selectedTable = QString("%1 (%2)").arg(table.name(), table.isEmpty() ? "Trống" : "Có khách"); break; }
    }
    m_selectedTableLabel->setText("Bàn đang chọn: " + selectedTable);

    if (tableId <= 0) {
        m_totalLabel->setText("Tổng: 0 đ");
        m_discountLabel->setText("Giảm: 0 đ");
        m_finalLabel->setText("Thanh toán: 0 đ");
        return;
    }

    auto* order = m_system.orders().getOpenOrder(tableId);
    if (!order) {
        m_totalLabel->setText("Tổng: 0 đ");
        m_discountLabel->setText("Giảm: 0 đ");
        m_finalLabel->setText("Thanh toán: 0 đ");
        return;
    }

    const auto& items = order->items();
    m_orderList->setRowCount(items.size());
    for (int r = 0; r < items.size(); ++r) {
        const auto* menuItem = m_system.menu().findItemById(items[r].menuItemId());
        m_orderList->setItem(r, 0, new QTableWidgetItem(QString::number(items[r].menuItemId())));
        m_orderList->setItem(r, 1, new QTableWidgetItem(menuItem ? menuItem->name() : "Không rõ"));
        m_orderList->setItem(r, 2, new QTableWidgetItem(QString::number(items[r].quantity())));
        m_orderList->setItem(r, 3, new QTableWidgetItem(money(items[r].subtotal())));
    }

    const double total = order->total();
    const double discount = m_system.promotions().discountAmount(currentPromotionCode(), total);
    m_totalLabel->setText("Tổng: " + money(total));
    m_discountLabel->setText("Giảm: " + money(discount));
    m_finalLabel->setText("Thanh toán: " + money(total - discount));
}

void SaleWindow::onTableSelected() { refreshOrder(); }

void SaleWindow::onMenuSelected() {
    const int itemId = selectedMenuItemId();
    QString selectedMenu = "chưa chọn";
    if (auto* item = m_system.menu().findItemById(itemId)) selectedMenu = item->name() + " - " + money(item->price());
    m_selectedMenuLabel->setText("Món đang chọn: " + selectedMenu);
}

void SaleWindow::addItemToOrder() {
    const int tableId = selectedTableId();
    const int itemId = selectedMenuItemId();
    const int quantity = m_quantitySpin->value();
    if (tableId <= 0) { QMessageBox::warning(this, "Thiếu bàn", "Vui lòng chọn bàn."); return; }
    if (itemId <= 0) { QMessageBox::warning(this, "Thiếu món", "Vui lòng chọn món."); return; }

    auto* menuItem = m_system.menu().findItemById(itemId);
    if (!menuItem) { QMessageBox::warning(this, "Lỗi", "Không tìm thấy món đã chọn."); return; }

    // v2.6.0: trừ kho ngay khi thêm món để nhân viên thấy tồn kho thay đổi tức thì.
    // Đây là cách "giữ chỗ nguyên liệu" cho order đang mở. Nếu thêm order thất bại
    // thì hệ thống sẽ hoàn nguyên kho ngay bên dưới để không làm sai dữ liệu.
    const auto stockResult = m_system.inventory().reserveForMenuItem(itemId, menuItem->name(), quantity);
    if (!stockResult.ok) {
        QMessageBox::warning(this, "Không đủ nguyên liệu", stockResult.message);
        return;
    }

    if (!m_system.orders().addItem(tableId, itemId, quantity)) {
        m_system.inventory().restoreForMenuItem(itemId, menuItem->name(), quantity);
        QMessageBox::warning(this, "Lỗi", "Không thể thêm món vào order. Kho đã được hoàn nguyên.");
        return;
    }

    m_system.saveAll();
    refreshTables();
    restoreSelection(m_tableList, tableId);
    refreshOrder();

    if (!stockResult.warnings.isEmpty()) {
        QMessageBox::warning(this, "Cảnh báo tồn kho", stockResult.warnings.join("\n"));
    }
}

void SaleWindow::removeSelectedOrderItem() {
    const int tableId = selectedTableId();
    const int itemId = selectedOrderMenuItemId();
    if (tableId <= 0) { QMessageBox::warning(this, "Thiếu bàn", "Vui lòng chọn bàn."); return; }
    if (itemId <= 0) { QMessageBox::warning(this, "Thiếu món", "Vui lòng chọn món trong order để xóa."); return; }

    int removedQuantity = 0;
    if (auto* order = m_system.orders().getOpenOrder(tableId)) {
        for (const auto& item : order->items()) {
            if (item.menuItemId() == itemId) { removedQuantity = item.quantity(); break; }
        }
    }

    auto* menuItem = m_system.menu().findItemById(itemId);
    if (!m_system.orders().removeItem(tableId, itemId)) {
        QMessageBox::warning(this, "Lỗi", "Không thể xóa món khỏi order.");
        return;
    }

    // Vì kho đã bị trừ lúc thêm món, xóa món khỏi order phải cộng lại nguyên liệu.
    // Nếu không làm bước này, nhân viên bấm nhầm rồi xóa món sẽ làm hao hụt kho ảo.
    if (menuItem && removedQuantity > 0) {
        m_system.inventory().restoreForMenuItem(itemId, menuItem->name(), removedQuantity);
    }

    m_system.saveAll();
    refreshTables();
    restoreSelection(m_tableList, tableId);
    refreshOrder();
}

void SaleWindow::clearInput() {
    m_quantitySpin->setValue(1);
    if (m_promotionCombo) m_promotionCombo->setCurrentIndex(0);
    m_menuList->clearSelection();
    m_selectedMenuLabel->setText("Món đang chọn: chưa chọn");
}

void SaleWindow::checkout() {
    const int tableId = selectedTableId();
    if (tableId <= 0) { QMessageBox::warning(this, "Thiếu bàn", "Vui lòng chọn bàn cần thanh toán."); return; }
    refreshPromotionCodes();

    const QString customerName = m_customerNameEdit ? m_customerNameEdit->text().trimmed() : QString{};
    QString inputError;
    if (!InputValidator::validateTextField(customerName, "Tên khách hàng", &inputError, true)) {
        QMessageBox::warning(this, "Dữ liệu không hợp lệ", inputError);
        return;
    }

    QString error;
    auto* payment = m_system.payments().checkout(tableId,
                                                 m_paymentMethodCombo->currentText(),
                                                 currentPromotionCode(),
                                                 customerName,
                                                 &error);
    if (!payment) { QMessageBox::warning(this, "Thanh toán thất bại", error); return; }

    QString billContent;
    QString tableName = "Không rõ";
    for (const auto& t : m_system.tables().tables()) {
        if (t.id() == tableId) { tableName = t.name(); break; }
    }

    auto* staff = m_system.staff().findById(m_staffId);
    QString staffName = staff ? staff->fullName() : "Không rõ";

    for (const auto& order : m_system.orders().orders()) {
        if (order.id() == payment->orderId()) { 
            m_system.invoices().createInvoice(order, *payment); 
            billContent += "             HÓA ĐƠN THANH TOÁN           \n";
            billContent += QString("Ngày: %1\n").arg(payment->paidAt());
            billContent += QString("Bàn: %1\n").arg(tableName);
            billContent += QString("Khách hàng: %1\n").arg(payment->customerName().isEmpty() ? "Khách lẻ" : payment->customerName());
            billContent += QString("Thu ngân: %1\n").arg(staffName);
            billContent += "----------------------------------------\n";
            billContent += "CHI TIẾT MÓN:\n";
            for (const auto& item : order.items()) {
                auto* menuItem = m_system.menu().findItemById(item.menuItemId());
                QString itemName = menuItem ? menuItem->name() : "Món đã xóa";
                billContent += QString("- %1\n   x%2 : %3\n")
                                   .arg(itemName)
                                   .arg(item.quantity())
                                   .arg(money(item.subtotal()));
            }
            billContent += "----------------------------------------\n";
            billContent += QString("Tổng cộng: %1\n").arg(money(payment->beforeDiscount()));
            if (payment->discountAmount() > 0) {
                billContent += QString("Khuyến mãi (%1): -%2\n").arg(payment->promotionCode(), money(payment->discountAmount()));
            }
            billContent += "----------------------------------------\n";
            billContent += QString("THANH TOÁN: %1\n").arg(money(payment->finalAmount()));
            billContent += QString("Phương thức: %1\n").arg(payment->method());
            billContent += "========================================";
            break; 
        }
    }
    m_system.saveAll();

    // Lưu bill ra file text
    QDir dir("data/bills");
    if (!dir.exists()) dir.mkpath(".");
    QFile billFile(QString("data/bills/Bill_Payment_%1.txt").arg(payment->id()));
    if (billFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&billFile);
        out.setEncoding(QStringConverter::Utf8);
        out << billContent;
        billFile.close();
    }

    QMessageBox::information(this, "Thanh toán thành công", billContent);

    if (m_promotionCombo) m_promotionCombo->setCurrentIndex(0);
    if (m_customerNameEdit) m_customerNameEdit->clear();
    refreshTables();
    refreshOrder();
}

void SaleWindow::returnToDashboard() {
    m_system.saveAll();
    close();
}

void SaleWindow::restoreSelection(QTableWidget* table, int id) const {
    if (!table || id <= 0) return;
    for (int r = 0; r < table->rowCount(); ++r) {
        const auto* item = table->item(r, 0);
        if (item && item->text().toInt() == id) {
            table->setCurrentCell(r, 0);
            table->selectRow(r);
            return;
        }
    }
}

QString SaleWindow::currentPromotionCode() const {
    if (!m_promotionCombo) return {};
    return m_promotionCombo->currentData().toString().trimmed();
}

QString SaleWindow::money(double value) const { return QString::number(value, 'f', 0) + " đ"; }
int SaleWindow::selectedIdFrom(QTableWidget* table) const {
    const int row = table ? table->currentRow() : -1;
    if (row < 0 || !table->item(row, 0)) return 0;
    return table->item(row, 0)->text().toInt();
}
int SaleWindow::selectedTableId() const { return selectedIdFrom(m_tableList); }
int SaleWindow::selectedMenuItemId() const { return selectedIdFrom(m_menuList); }
int SaleWindow::selectedOrderMenuItemId() const { return selectedIdFrom(m_orderList); }
