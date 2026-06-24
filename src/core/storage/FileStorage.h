#pragma once
#include <QString>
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

/**
 * @brief Lớp lưu và đọc dữ liệu bằng file text UTF-8.
 *
 * FileStorage không xử lý nghiệp vụ. Nó chỉ chuyển dữ liệu giữa các QVector
 * trong CafeSystem và các file trong thư mục data/. Nhờ đó dữ liệu thêm mới
 * vẫn còn khi tắt/mở lại ứng dụng.
 */
class FileStorage {
public:
    /**
     * @brief Tạo storage với thư mục dữ liệu đã chuẩn hóa.
     *
     * dataDir được truyền từ AppPaths để tránh lỗi chạy ở thư mục build thì
     * tạo nhầm build/data, còn chạy ở project root thì tạo project/data.
     */
    explicit FileStorage(QString dataDir = "data");

    /**
     * @brief Đọc toàn bộ dữ liệu từ thư mục data/.
     * @return true nếu đọc được dữ liệu cốt lõi; false nếu chưa có dữ liệu.
     */
    bool loadAll(QVector<Account>& accounts,
                 QVector<StaffProfile>& staff,
                 QVector<Category>& categories,
                 QVector<MenuItem>& items,
                 QVector<CafeTable>& tables,
                 QVector<Order>& orders,
                 QVector<Payment>& payments,
                 QVector<Promotion>& promotions,
                 QVector<Invoice>& invoices,
                 QVector<Shift>& shifts,
                 QVector<InventoryRecord>& inventory) const;

    /** @brief Ghi toàn bộ dữ liệu hiện tại ra các file text. */
    bool saveAll(const QVector<Account>& accounts,
                 const QVector<StaffProfile>& staff,
                 const QVector<Category>& categories,
                 const QVector<MenuItem>& items,
                 const QVector<CafeTable>& tables,
                 const QVector<Order>& orders,
                 const QVector<Payment>& payments,
                 const QVector<Promotion>& promotions,
                 const QVector<Invoice>& invoices,
                 const QVector<Shift>& shifts,
                 const QVector<InventoryRecord>& inventory) const;

    /** @brief Tạo thư mục backup và copy tất cả file .txt hiện có. */
    bool createBackup(const QString& backupName) const;

private:
    QString m_dataDir;
    bool writeTextFile(const QString& fileName, const QString& content) const;
    QVector<QString> readTextLines(const QString& fileName) const;
};
