#pragma once
#include <utility>

#include <QString>

/**
 * @brief Bản ghi kho/nguyên liệu.
 */
class InventoryRecord {
public:
    InventoryRecord() = default;
    InventoryRecord(int id, QString name, double quantity, QString unit, double minQuantity, int relatedMenuItemId = 0)
        : m_id(id), m_name(std::move(name)), m_quantity(quantity), m_unit(std::move(unit)),
          m_minQuantity(minQuantity), m_relatedMenuItemId(relatedMenuItemId) {}

    int id() const { return m_id; }
    QString name() const { return m_name; }
    double quantity() const { return m_quantity; }
    QString unit() const { return m_unit; }
    double minQuantity() const { return m_minQuantity; }
    int relatedMenuItemId() const { return m_relatedMenuItemId; }
    bool isLowStock() const { return m_quantity <= m_minQuantity; }

    void importStock(double amount) { m_quantity += amount; }
    void exportStock(double amount) { m_quantity -= amount; if (m_quantity < 0) m_quantity = 0; }
    void setQuantity(double value) { m_quantity = value; }

private:
    int m_id{0};
    QString m_name;
    double m_quantity{0.0};
    QString m_unit;
    double m_minQuantity{0.0};
    int m_relatedMenuItemId{0};
};
