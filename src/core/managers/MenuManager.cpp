#include "core/managers/MenuManager.h"

MenuManager::MenuManager(QVector<Category>& categories, QVector<MenuItem>& menuItems)
    : m_categories(categories), m_menuItems(menuItems) {}

bool MenuManager::addCategory(const QString& name) {
    m_categories.push_back(Category(nextCategoryId(), name));
    return true;
}

bool MenuManager::addMenuItem(const QString& name, double price, int categoryId, ItemType type) {
    m_menuItems.push_back(MenuItem(nextItemId(), name, price, categoryId, type, true));
    return true;
}

bool MenuManager::updateMenuItem(int itemId, const QString& name, double price,
                                 int categoryId, ItemType type, bool available) {
    if (auto* item = findItemById(itemId)) {
        item->update(name, price, categoryId, type);
        item->setAvailable(available);
        return true;
    }
    return false;
}

bool MenuManager::deleteMenuItem(int itemId) {
    for (int i = 0; i < m_menuItems.size(); ++i) {
        if (m_menuItems[i].id() == itemId) { m_menuItems.removeAt(i); return true; }
    }
    return false;
}

MenuItem* MenuManager::findItemById(int itemId) {
    for (auto& item : m_menuItems) if (item.id() == itemId) return &item;
    return nullptr;
}

const QVector<Category>& MenuManager::categories() const { return m_categories; }
const QVector<MenuItem>& MenuManager::menuItems() const { return m_menuItems; }

QVector<MenuItem> MenuManager::availableItems() const {
    QVector<MenuItem> result;
    for (const auto& item : m_menuItems) if (item.isAvailable()) result.push_back(item);
    return result;
}

int MenuManager::nextCategoryId() const {
    int id = 1; for (const auto& c : m_categories) id = qMax(id, c.id() + 1); return id;
}
int MenuManager::nextItemId() const {
    int id = 1; for (const auto& item : m_menuItems) id = qMax(id, item.id() + 1); return id;
}
