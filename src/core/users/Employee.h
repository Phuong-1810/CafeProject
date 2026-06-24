#pragma once

#include "core/users/User.h"

/**
 * @brief Nhân viên bán hàng đăng nhập hệ thống.
 *
 * Employee liên kết đến StaffProfile bằng staffId. Employee không kế thừa Admin
 * và StaffProfile không kế thừa Employee.
 */
class Employee final : public User {
public:
    Employee(int userId, QString username, QString fullName, int staffId)
        : User(userId, std::move(username), std::move(fullName)), m_staffId(staffId) {}

    Role role() const override { return Role::Employee; }
    bool canAccessAdminPanel() const override { return false; }
    int staffId() const { return m_staffId; }

private:
    int m_staffId{0};
};
