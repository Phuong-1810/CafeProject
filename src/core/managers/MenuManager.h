#pragma once
#include <QVector>
#include "core/models/Category.h"
#include "core/models/MenuItem.h"

/** @brief Quản lý danh mục và món trong menu. */
class MenuManager {
public:
    MenuManager(QVector<Category>& categories, QVector<MenuItem>& menuItems);
    bool addCategory(const QString& name);
    bool addMenuItem(const QString& name, double price, int categoryId, ItemType type);

    /**
     * @brief Cập nhật món thay vì để UI sửa trực tiếp vào QVector.
     *
     * Manager chịu trách nhiệm tìm đúng object và gọi method update của
     * MenuItem. Cách này giúp UI chỉ gửi yêu cầu nghiệp vụ, còn dữ liệu thật
     * vẫn được bảo vệ bởi lớp quản lý.
     */
    bool updateMenuItem(int itemId, const QString& name, double price,
                        int categoryId, ItemType type, bool available);

    bool deleteMenuItem(int itemId);
    MenuItem* findItemById(int itemId);
    const QVector<Category>& categories() const;
    const QVector<MenuItem>& menuItems() const;
    QVector<MenuItem> availableItems() const;
private:
    QVector<Category>& m_categories;
    QVector<MenuItem>& m_menuItems;
    int nextCategoryId() const;
    int nextItemId() const;
};
