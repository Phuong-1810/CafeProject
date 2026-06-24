#pragma once

#include <QString>
#include "core/models/Enums.h"

/**
 * @brief Lớp cha trừu tượng cho mọi người dùng đăng nhập hệ thống.
 *
 * User chỉ biểu diễn actor sử dụng phần mềm, không phải hồ sơ nhân viên.
 * Admin và Employee kế thừa User để thể hiện quan hệ is-a đúng chuẩn OOP.
 */
class User {
public:
    User(int userId, QString username, QString fullName)
        : m_userId(userId), m_username(std::move(username)), m_fullName(std::move(fullName)) {}
    virtual ~User() = default;

    int userId() const { return m_userId; }
    QString username() const { return m_username; }
    QString fullName() const { return m_fullName; }

    /** @brief Trả về vai trò cụ thể của user. */
    virtual Role role() const = 0;

    /** @brief Kiểm tra user có được mở dashboard quản trị không. */
    virtual bool canAccessAdminPanel() const = 0;

private:
    int m_userId{0};
    QString m_username;
    QString m_fullName;
};
