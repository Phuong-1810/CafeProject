#include "core/managers/AuthManager.h"
#include "core/storage/PasswordHasher.h"

AuthManager::AuthManager(QVector<Account>& accounts, QVector<StaffProfile>& staffProfiles)
    : m_accounts(accounts), m_staffProfiles(staffProfiles) {}

AuthResult AuthManager::login(const QString& username, const QString& password) const {
    const QString hash = PasswordHasher::hash(password);
    for (const auto& acc : m_accounts) {
        if (acc.username() == username && acc.passwordHash() == hash && acc.isActive()) {
            QString fullName = username;
            for (const auto& staff : m_staffProfiles) {
                if (staff.staffId() == acc.staffId()) {
                    fullName = staff.fullName();
                    break;
                }
            }
            return {true, acc.role(), acc.staffId(), acc.username(), fullName, QStringLiteral("Đăng nhập thành công")};
        }
    }
    return {false, Role::Employee, 0, {}, {}, QStringLiteral("Sai tài khoản hoặc mật khẩu")};
}
