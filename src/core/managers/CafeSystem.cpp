#include "core/managers/CafeSystem.h"
#include "core/storage/PasswordHasher.h"
#include "core/utils/AppPaths.h"
#include <QDate>

CafeSystem::CafeSystem() : m_storage(AppPaths::dataDir()) {
    if (!m_storage.loadAll(m_accounts, m_staffProfiles, m_categories, m_menuItems,
                           m_tables, m_orders, m_payments, m_promotions,
                           m_invoices, m_shifts, m_inventoryRecords)) {
        loadDemoData();
        saveAll();
    }

    m_authManager = std::make_unique<AuthManager>(m_accounts, m_staffProfiles);
    m_accountManager = std::make_unique<AccountManager>(m_accounts);
    m_staffManager = std::make_unique<StaffManager>(m_staffProfiles);
    m_menuManager = std::make_unique<MenuManager>(m_categories, m_menuItems);
    m_tableManager = std::make_unique<TableManager>(m_tables);
    m_orderManager = std::make_unique<OrderManager>(m_orders, m_tables, m_menuItems);
    m_promotionManager = std::make_unique<PromotionManager>(m_promotions);
    m_paymentManager = std::make_unique<PaymentManager>(m_payments, m_orders, m_tables, *m_promotionManager);
    m_invoiceManager = std::make_unique<InvoiceManager>(m_invoices);
    m_shiftManager = std::make_unique<ShiftManager>(m_shifts, m_staffProfiles);
    m_inventoryManager = std::make_unique<InventoryManager>(m_inventoryRecords);
    m_reportManager = std::make_unique<ReportManager>(m_payments);
    m_backupManager = std::make_unique<BackupManager>(m_storage);

    ensureDefaultInventoryRecords();
    saveAll();
}

void CafeSystem::loadDemoData() {
    if (!m_accounts.isEmpty()) return;

    m_staffProfiles = {
        StaffProfile(1, "admin", "Quản trị viên", "0900000001", "Admin", "2026-01-01"),
        StaffProfile(2, "employee", "Nhân viên bán hàng", "0900000002", "Cashier", "2026-01-02")
    };

    m_accounts = {
        Account(1, "admin", PasswordHasher::hash("admin"), Role::Admin, 1),
        Account(2, "employee", PasswordHasher::hash("123"), Role::Employee, 2)
    };

    m_categories = {
        Category(1, "Nước uống"),
        Category(2, "Đồ ăn"),
        Category(3, "Bánh ngọt")
    };

    m_menuItems = {
        MenuItem(1, "Cà phê sữa", 18000, 1, ItemType::Drink),
        MenuItem(2, "Trà đào", 25000, 1, ItemType::Drink),
        MenuItem(3, "Matcha đá", 30000, 1, ItemType::Drink),
        MenuItem(4, "Bánh mì", 20000, 2, ItemType::Food),
        MenuItem(5, "Tiramisu", 35000, 3, ItemType::Food)
    };

    for (int i = 1; i <= 10; ++i) m_tables.push_back(CafeTable(i, QString("Bàn %1").arg(i)));

    m_promotions = {
        Promotion(1, "SALE10", "Giảm 10%", 10, 50000),
        Promotion(2, "VIP15", "Giảm 15% hóa đơn từ 100k", 15, 100000)
    };

    // Chỉ nhân viên bán hàng mẫu có ca làm. Admin chỉ quản lý ca, không có ca cá nhân.
    m_shifts = {
        Shift(1, 2, QDate::currentDate().toString("yyyy-MM-dd"), "07:00", "12:00"),
        Shift(2, 2, QDate::currentDate().addDays(1).toString("yyyy-MM-dd"), "13:00", "18:00")
    };

    m_inventoryRecords = {
        InventoryRecord(1, "Cà phê", 5, "kg", 1),
        InventoryRecord(2, "Sữa đặc", 12, "lon", 3),
        InventoryRecord(3, "Trà đào", 8, "chai", 2),
        InventoryRecord(4, "Bột matcha", 3, "kg", 0.5),
        InventoryRecord(5, "Bánh mì", 20, "ổ", 5),
        InventoryRecord(6, "Tiramisu", 10, "miếng", 3)
    };
}

void CafeSystem::ensureDefaultInventoryRecords() {
    auto hasIngredient = [this](const QString& name) {
        const QString target = name.trimmed().simplified().toLower();
        for (const auto& r : m_inventoryRecords) {
            if (r.name().trimmed().simplified().toLower() == target) return true;
        }
        return false;
    };

    auto nextId = [this]() {
        int id = 1;
        for (const auto& r : m_inventoryRecords) id = qMax(id, r.id() + 1);
        return id;
    };

    auto addIfMissing = [&](const QString& name, double quantity, const QString& unit, double minQuantity) {
        if (!hasIngredient(name)) {
            m_inventoryRecords.push_back(InventoryRecord(nextId(), name, quantity, unit, minQuantity));
        }
    };

    // Các nguyên liệu này phục vụ recipe demo trong InventoryManager. Tách phần
    // bổ sung dữ liệu khỏi loadDemoData để khi nâng cấp từ data cũ v2.5, app
    // không reset dữ liệu người dùng nhưng vẫn có đủ nguyên liệu để trừ kho.
    addIfMissing("Cà phê", 5, "kg", 1);
    addIfMissing("Sữa đặc", 12, "lon", 3);
    addIfMissing("Trà đào", 8, "chai", 2);
    addIfMissing("Bột matcha", 3, "kg", 0.5);
    addIfMissing("Bánh mì", 20, "ổ", 5);
    addIfMissing("Tiramisu", 10, "miếng", 3);
}

bool CafeSystem::saveAll() const {
    return m_storage.saveAll(m_accounts, m_staffProfiles, m_categories, m_menuItems,
                             m_tables, m_orders, m_payments, m_promotions,
                             m_invoices, m_shifts, m_inventoryRecords);
}
