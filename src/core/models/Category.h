#pragma once
#include <utility>

#include <QString>

/**
 * @brief Danh mục món, ví dụ: Nước uống, Đồ ăn, Bánh ngọt.
 */
class Category {
public:
    Category() = default;
    Category(int id, QString name) : m_id(id), m_name(std::move(name)) {}

    int id() const { return m_id; }
    QString name() const { return m_name; }
    void setName(const QString& name) { m_name = name; }

private:
    int m_id{0};
    QString m_name;
};
