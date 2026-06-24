#pragma once
#include <QVector>
#include "core/models/Order.h"
#include "core/models/CafeTable.h"
#include "core/models/MenuItem.h"

/** @brief Quản lý order, order item và trạng thái bàn. */
class OrderManager {
public:
    OrderManager(QVector<Order>& orders, QVector<CafeTable>& tables, QVector<MenuItem>& menuItems);
    Order* createOrder(int tableId);
    Order* getOpenOrder(int tableId);
    bool addItem(int tableId, int menuItemId, int quantity);
    /**
     * @brief Xóa một món khỏi order đang mở.
     *
     * Nếu món bị xóa là món cuối cùng, order được hủy và bàn quay về Trống.
     * Cách này tránh lỗi UI hiển thị bàn Có khách nhưng order lại rỗng.
     */
    bool removeItem(int tableId, int menuItemId);
    double calculateTotal(int tableId) const;
    const QVector<Order>& orders() const;
private:
    QVector<Order>& m_orders;
    QVector<CafeTable>& m_tables;
    QVector<MenuItem>& m_menuItems;
    int nextOrderId() const;
    MenuItem* findItem(int itemId);
    CafeTable* findTable(int tableId);
    void recomputeTableStatus(int tableId);
};
