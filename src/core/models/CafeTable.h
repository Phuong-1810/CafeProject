#pragma once
#include <utility>

#include <QString>
#include "core/models/Enums.h"

/**
 * @brief Bàn trong quán cà phê.
 */
class CafeTable {
public:
    CafeTable() = default;
    CafeTable(int id, QString name, TableStatus status = TableStatus::Empty)
        : m_id(id), m_name(std::move(name)), m_status(status) {}

    int id() const { return m_id; }
    QString name() const { return m_name; }
    TableStatus status() const { return m_status; }
    bool isEmpty() const { return m_status == TableStatus::Empty; }

    void setName(const QString& value) { m_name = value; }
    void setEmpty() { m_status = TableStatus::Empty; }
    void setOccupied() { m_status = TableStatus::Occupied; }

private:
    int m_id{0};
    QString m_name;
    TableStatus m_status{TableStatus::Empty};
};
