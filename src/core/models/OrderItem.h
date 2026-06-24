#pragma once

/**
 * @brief Một dòng món trong order.
 *
 * OrderItem tham chiếu MenuItem bằng menuItemId nhưng lưu unitPrice riêng để
 * giữ giá tại thời điểm bán.
 */
class OrderItem {
public:
    OrderItem() = default;
    OrderItem(int menuItemId, int quantity, double unitPrice)
        : m_menuItemId(menuItemId), m_quantity(quantity), m_unitPrice(unitPrice) {}

    int menuItemId() const { return m_menuItemId; }
    int quantity() const { return m_quantity; }
    double unitPrice() const { return m_unitPrice; }
    double subtotal() const { return m_quantity * m_unitPrice; }

    void setQuantity(int value) { m_quantity = value; }
    void addQuantity(int value) { m_quantity += value; }

private:
    int m_menuItemId{0};
    int m_quantity{0};
    double m_unitPrice{0.0};
};
