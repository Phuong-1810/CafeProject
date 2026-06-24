#pragma once

#include <memory>
#include <QVector>
#include "core/models/Account.h"
#include "core/models/StaffProfile.h"
#include "core/models/Category.h"
#include "core/models/MenuItem.h"
#include "core/models/CafeTable.h"
#include "core/models/Order.h"
#include "core/models/Payment.h"
#include "core/models/Promotion.h"
#include "core/models/Invoice.h"
#include "core/models/Shift.h"
#include "core/models/InventoryRecord.h"

#include "core/managers/AuthManager.h"
#include "core/managers/AccountManager.h"
#include "core/managers/StaffManager.h"
#include "core/managers/MenuManager.h"
#include "core/managers/TableManager.h"
#include "core/managers/OrderManager.h"
#include "core/managers/PromotionManager.h"
#include "core/managers/PaymentManager.h"
#include "core/managers/InvoiceManager.h"
#include "core/managers/ShiftManager.h"
#include "core/managers/InventoryManager.h"
#include "core/managers/ReportManager.h"
#include "core/managers/BackupManager.h"
#include "core/storage/FileStorage.h"

/**
 * @brief Lớp trung tâm sở hữu dữ liệu và các manager nghiệp vụ.
 */
class CafeSystem {
public:
    CafeSystem();

    /** @brief Khởi tạo dữ liệu mẫu cho demo. */
    void loadDemoData();

    /** @brief Lưu toàn bộ dữ liệu ra file text. */
    bool saveAll() const;

    /**
     * @brief Bổ sung nguyên liệu demo còn thiếu khi load data từ bản cũ.
     *
     * Người dùng có thể chạy tiếp data của v2.5 chỉ có một vài nguyên liệu.
     * Method này không xóa dữ liệu cũ, chỉ thêm các nguyên liệu còn thiếu để
     * chức năng trừ kho/cảnh báo của v2.6 hoạt động ngay khi nâng cấp.
     */
    void ensureDefaultInventoryRecords();

    AuthManager& auth() { return *m_authManager; }
    AccountManager& accounts() { return *m_accountManager; }
    StaffManager& staff() { return *m_staffManager; }
    MenuManager& menu() { return *m_menuManager; }
    TableManager& tables() { return *m_tableManager; }
    OrderManager& orders() { return *m_orderManager; }
    PromotionManager& promotions() { return *m_promotionManager; }
    PaymentManager& payments() { return *m_paymentManager; }
    InvoiceManager& invoices() { return *m_invoiceManager; }
    ShiftManager& shifts() { return *m_shiftManager; }
    InventoryManager& inventory() { return *m_inventoryManager; }
    ReportManager& reports() { return *m_reportManager; }
    BackupManager& backups() { return *m_backupManager; }

private:
    QVector<Account> m_accounts;
    QVector<StaffProfile> m_staffProfiles;
    QVector<Category> m_categories;
    QVector<MenuItem> m_menuItems;
    QVector<CafeTable> m_tables;
    QVector<Order> m_orders;
    QVector<Payment> m_payments;
    QVector<Promotion> m_promotions;
    QVector<Invoice> m_invoices;
    QVector<Shift> m_shifts;
    QVector<InventoryRecord> m_inventoryRecords;

    FileStorage m_storage;

    std::unique_ptr<AuthManager> m_authManager;
    std::unique_ptr<AccountManager> m_accountManager;
    std::unique_ptr<StaffManager> m_staffManager;
    std::unique_ptr<MenuManager> m_menuManager;
    std::unique_ptr<TableManager> m_tableManager;
    std::unique_ptr<OrderManager> m_orderManager;
    std::unique_ptr<PromotionManager> m_promotionManager;
    std::unique_ptr<PaymentManager> m_paymentManager;
    std::unique_ptr<InvoiceManager> m_invoiceManager;
    std::unique_ptr<ShiftManager> m_shiftManager;
    std::unique_ptr<InventoryManager> m_inventoryManager;
    std::unique_ptr<ReportManager> m_reportManager;
    std::unique_ptr<BackupManager> m_backupManager;
};
