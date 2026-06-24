#pragma once
#include <utility>

#include <QString>
#include "core/models/Enums.h"

/**
 * @brief Món bán trong quán cà phê.
 */
class MenuItem {
public:
    MenuItem() = default;

    MenuItem(int id, QString name, double price, int categoryId, ItemType type, bool available = true)
        : m_id(id), m_name(std::move(name)), m_price(price), m_categoryId(categoryId),
          m_type(type), m_available(available) {}

    int id() const { return m_id; }
    QString name() const { return m_name; }
    double price() const { return m_price; }
    int categoryId() const { return m_categoryId; }
    ItemType type() const { return m_type; }
    bool isAvailable() const { return m_available; }

    void update(const QString& name, double price, int categoryId, ItemType type) {
        m_name = name;
        m_price = price;
        m_categoryId = categoryId;
        m_type = type;
    }

    void changePrice(double value) { m_price = value; }
    void setAvailable(bool value) { m_available = value; }

private:
    int m_id{0};
    QString m_name;
    double m_price{0.0};
    int m_categoryId{0};
    ItemType m_type{ItemType::Drink};
    bool m_available{true};
};
