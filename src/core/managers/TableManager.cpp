#include "core/managers/TableManager.h"

TableManager::TableManager(QVector<CafeTable>& tables) : m_tables(tables) {}

bool TableManager::addTable(const QString& name) { m_tables.push_back(CafeTable(nextTableId(), name)); return true; }

bool TableManager::updateTableName(int tableId, const QString& name) {
    if (auto* table = findById(tableId)) {
        table->setName(name);
        return true;
    }
    return false;
}

bool TableManager::deleteTable(int tableId) {
    for (int i = 0; i < m_tables.size(); ++i) if (m_tables[i].id() == tableId) { m_tables.removeAt(i); return true; }
    return false;
}
bool TableManager::setEmpty(int tableId) { if (auto* t = findById(tableId)) { t->setEmpty(); return true; } return false; }
bool TableManager::setOccupied(int tableId) { if (auto* t = findById(tableId)) { t->setOccupied(); return true; } return false; }
CafeTable* TableManager::findById(int tableId) { for (auto& t : m_tables) if (t.id() == tableId) return &t; return nullptr; }
const QVector<CafeTable>& TableManager::tables() const { return m_tables; }
int TableManager::nextTableId() const { int id = 1; for (const auto& t : m_tables) id = qMax(id, t.id()+1); return id; }
