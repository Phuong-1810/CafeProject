#pragma once

#include <QVector>
#include <QString>
#include "core/models/Account.h"
#include "core/models/StaffProfile.h"

/**
 * @brief Kết quả đăng nhập trả về cho UI.
 */
struct AuthResult {
    bool success{false};
    Role role{Role::Employee};
    int staffId{0};
    QString username;
    QString fullName;
    QString message;
};

/**
 * @brief Xử lý đăng nhập và phân quyền người dùng.
 */
class AuthManager {
public:
    AuthManager(QVector<Account>& accounts, QVector<StaffProfile>& staffProfiles);

    /**
     * @brief Kiểm tra username/password và trả về role nếu hợp lệ.
     */
    AuthResult login(const QString& username, const QString& password) const;

private:
    QVector<Account>& m_accounts;
    QVector<StaffProfile>& m_staffProfiles;
};
