#pragma once

#include <QString>

/**
 * @brief Thông tin khách hàng.
 */
class Customer {
public:
    Customer() = default;

    Customer(QString phone, QString name, int points)
        : m_phone(std::move(phone)), m_name(std::move(name)), m_points(points) {}

    QString phone() const { return m_phone; }
    QString name() const { return m_name; }
    int points() const { return m_points; }

    void addPoints(int amount) { m_points += amount; }
    void deductPoints(int amount) { m_points -= amount; }

private:
    QString m_phone;
    QString m_name;
    int m_points{0};
};
