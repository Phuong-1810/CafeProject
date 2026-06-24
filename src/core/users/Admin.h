#pragma once

#include "core/users/User.h"

/**
 * @brief Người quản trị hệ thống.
 */
class Admin final : public User {
public:
    using User::User;
    Role role() const override { return Role::Admin; }
    bool canAccessAdminPanel() const override { return true; }
};
