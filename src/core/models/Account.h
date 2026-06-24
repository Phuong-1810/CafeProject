#pragma once
#include <utility>

#include <QString>
#include "core/models/Enums.h"

/**
 * @brief Lưu thông tin tài khoản đăng nhập của người dùng.
 *
 * Account là dữ liệu xác thực, không phải là actor User. Sau khi đăng nhập,
 * AuthManager sẽ tạo ngữ cảnh User tương ứng theo Role.
 */
class Account {
public:
    Account() = default;

    Account(int id, QString username, QString passwordHash, Role role, int staffId, bool active = true)
        : m_id(id), m_username(std::move(username)), m_passwordHash(std::move(passwordHash)),
          m_role(role), m_staffId(staffId), m_active(active) {}

    int id() const { return m_id; }
    QString username() const { return m_username; }
    QString passwordHash() const { return m_passwordHash; }
    Role role() const { return m_role; }
    int staffId() const { return m_staffId; }
    bool isActive() const { return m_active; }

    void setPasswordHash(const QString& value) { m_passwordHash = value; }
    void setRole(Role value) { m_role = value; }
    void setStaffId(int value) { m_staffId = value; }
    void setActive(bool value) { m_active = value; }

private:
    int m_id{0};
    QString m_username;
    QString m_passwordHash;
    Role m_role{Role::Employee};
    int m_staffId{0};
    bool m_active{true};
};
