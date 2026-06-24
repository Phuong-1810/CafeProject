#include "core/managers/CustomerManager.h"

CustomerManager::CustomerManager(QVector<Customer>& customers)
    : m_customers(customers) {}

Customer* CustomerManager::findByPhone(const QString& phone) {
    if (phone.isEmpty()) return nullptr;
    for (auto& c : m_customers) {
        if (c.phone() == phone) return &c;
    }
    return nullptr;
}

Customer* CustomerManager::addOrUpdateCustomer(const QString& phone, const QString& name) {
    if (phone.isEmpty()) return nullptr;
    auto* existing = findByPhone(phone);
    if (existing) {
        // Có thể update tên nếu cần, nhưng tạm thời giữ nguyên
        return existing;
    }
    m_customers.push_back(Customer(phone, name, 0));
    return &m_customers.last();
}

double CustomerManager::pointsToDiscount(int points) const {
    return points * 1000.0; // 1 điểm = 1000đ
}

const QVector<Customer>& CustomerManager::customers() const {
    return m_customers;
}
