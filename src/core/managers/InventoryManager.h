#pragma once
#include <QVector>
#include <QStringList>
#include "core/models/InventoryRecord.h"

/**
 * @brief Quản lý tồn kho/nguyên liệu.
 *
 * InventoryManager gom toàn bộ thao tác thêm/sửa/xóa/nhập/xuất kho vào một lớp
 * riêng để UI không sửa trực tiếp QVector. Nhờ đó logic kiểm tra số lượng âm,
 * cảnh báo tồn kho thấp và lưu dữ liệu được quản lý tập trung.
 *
 * Từ v2.6.0, manager này còn chịu trách nhiệm "giữ chỗ" nguyên liệu khi nhân
 * viên thêm món vào order. Lý do không đặt logic này trong SaleWindow là vì UI
 * chỉ nên nhận click và hiển thị thông báo; quy tắc mỗi món tiêu hao bao nhiêu
 * nguyên liệu là nghiệp vụ của hệ thống.
 */
class InventoryManager {
public:
    /**
     * @brief Kết quả kiểm tra/xuất kho cho một món bán.
     *
     * `ok=false` nghĩa là không đủ nguyên liệu hoặc món chưa có công thức kho.
     * `warnings` dùng để báo sau khi xuất kho, ví dụ nguyên liệu đã xuống dưới
     * mức tối thiểu. Tách riêng `message` và `warnings` giúp UI quyết định khi
     * nào chặn thao tác và khi nào chỉ cảnh báo.
     */
    struct StockResult {
        bool ok{true};
        QString message;
        QStringList warnings;
    };

    explicit InventoryManager(QVector<InventoryRecord>& records);

    bool addRecord(const QString& name, double quantity, const QString& unit, double minQuantity);
    bool updateRecord(int id, const QString& name, double quantity, const QString& unit, double minQuantity);
    bool deleteRecord(int id);
    bool importStock(int id, double quantity);
    bool exportStock(int id, double quantity);

    /**
     * @brief Kiểm tra và trừ nguyên liệu khi thêm món vào order.
     * @param menuItemId ID món bán.
     * @param menuItemName Tên món, dùng để suy ra công thức demo.
     * @param quantity Số lượng món bán.
     *
     * Trong bản demo không dùng database công thức riêng nên hệ thống dùng quy
     * tắc recipe mặc định theo tên món. Cách này đủ để chứng minh quan hệ giữa
     * bán hàng và tồn kho: bán càng nhiều thì kho giảm và cảnh báo sắp hết xuất
     * hiện ngay.
     */
    StockResult reserveForMenuItem(int menuItemId, const QString& menuItemName, int quantity);

    /**
     * @brief Hoàn nguyên nguyên liệu khi xóa món khỏi order.
     *
     * Vì nguyên liệu đã bị trừ lúc thêm món, nếu nhân viên xóa món trước khi
     * thanh toán thì phải cộng lại kho. Làm ở manager giúp dữ liệu kho không bị
     * mất khi người dùng thao tác sai rồi sửa lại.
     */
    void restoreForMenuItem(int menuItemId, const QString& menuItemName, int quantity);

    QVector<InventoryRecord> lowStockRecords() const;
    QStringList lowStockWarningMessages() const;
    const QVector<InventoryRecord>& records() const;
    InventoryRecord* findRecordById(int id);

private:
    struct IngredientUsage {
        int recordId{0};
        QString recordName;
        double amountPerItem{0.0};
    };

    QVector<InventoryRecord>& m_records;
    int nextRecordId() const;

    /** @brief Tạo recipe đơn giản cho các món demo dựa trên tên món. */
    QVector<IngredientUsage> recipeForMenuItem(int menuItemId, const QString& menuItemName) const;
    InventoryRecord* findRecordByName(const QString& name);
    const InventoryRecord* findRecordByName(const QString& name) const;
    QString normalizeName(const QString& value) const;
};
