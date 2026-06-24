#pragma once
#include <QVector>
#include "core/models/CafeTable.h"

/** @brief Quản lý bàn và trạng thái bàn. */
class TableManager {
public:
    explicit TableManager(QVector<CafeTable>& tables);
    bool addTable(const QString& name);

    /**
     * @brief Đổi tên bàn từ màn hình quản trị.
     *
     * Trạng thái bàn không nhập tay vì trạng thái phải phản ánh order đang mở.
     * Do đó chức năng sửa bàn chỉ đổi tên, còn Có khách/Trống được quản lý
     * bởi OrderManager và PaymentManager.
     */
    bool updateTableName(int tableId, const QString& name);

    bool deleteTable(int tableId);
    bool setEmpty(int tableId);
    bool setOccupied(int tableId);
    CafeTable* findById(int tableId);
    const QVector<CafeTable>& tables() const;
private:
    QVector<CafeTable>& m_tables;
    int nextTableId() const;
};
