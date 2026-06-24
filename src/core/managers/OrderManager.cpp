#include "core/managers/OrderManager.h"
#include <QDateTime>

OrderManager::OrderManager(QVector<Order>& orders, QVector<CafeTable>& tables, QVector<MenuItem>& menuItems)
    : m_orders(orders), m_tables(tables), m_menuItems(menuItems) {}

Order* OrderManager::createOrder(int tableId) {
    if (auto* open = getOpenOrder(tableId)) return open;
    m_orders.push_back(Order(nextOrderId(), tableId, QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")));
    if (auto* table = findTable(tableId)) table->setOccupied();
    return &m_orders.last();
}

Order* OrderManager::getOpenOrder(int tableId) {
    for (auto& order : m_orders) if (order.tableId() == tableId && order.status() == OrderStatus::Open) return &order;
    return nullptr;
}

bool OrderManager::addItem(int tableId, int menuItemId, int quantity) {
    if (quantity <= 0) return false;
    auto* menuItem = findItem(menuItemId);
    if (!menuItem || !menuItem->isAvailable()) return false;
    auto* order = createOrder(tableId);
    for (auto& item : order->items()) {
        if (item.menuItemId() == menuItemId) { item.addQuantity(quantity); return true; }
    }
    order->items().push_back(OrderItem(menuItemId, quantity, menuItem->price()));
    return true;
}

bool OrderManager::removeItem(int tableId, int menuItemId) {
    auto* order = getOpenOrder(tableId);
    if (!order) return false;

    auto& items = order->items();
    for (int i = 0; i < items.size(); ++i) {
        if (items[i].menuItemId() != menuItemId) continue;

        items.removeAt(i);

        // Khi order không còn món, giữ một order Open rỗng sẽ gây sai nghiệp vụ:
        // bàn vẫn Có khách nhưng khách không gọi món. Vì vậy hủy order và tính
        // lại trạng thái bàn ngay tại manager, không để UI tự xử lý.
        if (items.isEmpty()) {
            order->cancel();
        }
        recomputeTableStatus(tableId);
        return true;
    }
    return false;
}

double OrderManager::calculateTotal(int tableId) const {
    for (const auto& order : m_orders) if (order.tableId() == tableId && order.status() == OrderStatus::Open) return order.total();
    return 0.0;
}

const QVector<Order>& OrderManager::orders() const { return m_orders; }

int OrderManager::nextOrderId() const { int id = 1; for (const auto& o : m_orders) id = qMax(id, o.id()+1); return id; }
MenuItem* OrderManager::findItem(int itemId) { for (auto& item : m_menuItems) if (item.id() == itemId) return &item; return nullptr; }
CafeTable* OrderManager::findTable(int tableId) { for (auto& table : m_tables) if (table.id() == tableId) return &table; return nullptr; }


void OrderManager::recomputeTableStatus(int tableId) {
    auto* table = findTable(tableId);
    if (!table) return;

    bool hasNonEmptyOpenOrder = false;
    for (const auto& order : m_orders) {
        if (order.tableId() == tableId && order.status() == OrderStatus::Open && !order.items().isEmpty()) {
            hasNonEmptyOpenOrder = true;
            break;
        }
    }

    hasNonEmptyOpenOrder ? table->setOccupied() : table->setEmpty();
}
