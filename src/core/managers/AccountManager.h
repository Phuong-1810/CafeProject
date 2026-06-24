#pragma once
#include <QVector>
#include "core/models/Account.h"

/**
 * @brief Quản lý tài khoản đăng nhập.
 *
 * AccountManager chỉ quản lý Account. Hồ sơ nhân viên vẫn thuộc StaffManager.
 */
class AccountManager {
public:
    explicit AccountManager(QVector<Account>& accounts);

    /** @brief Thêm tài khoản mới, trả về false nếu trùng username. */
    bool addAccount(const Account& account);

    /** @brief Xóa tài khoản theo username. */
    bool deleteAccount(const QString& username);

    /** @brief Bật/tắt tài khoản theo username. */
    bool setActive(const QString& username, bool active);

    /** @brief Tìm tài khoản theo username. */
    Account* findByUsername(const QString& username);
    const Account* findByUsername(const QString& username) const;

    /** @brief Tìm tài khoản liên kết với staffId. */
    Account* findByStaffId(int staffId);
    const Account* findByStaffId(int staffId) const;

    /** @brief Kiểm tra staffId đã có tài khoản chưa. */
    bool staffHasAccount(int staffId) const;

    /** @brief Sinh ID tài khoản tiếp theo. */
    int nextAccountId() const;

    /** @brief Danh sách tài khoản hiện có. */
    const QVector<Account>& accounts() const;
private:
    QVector<Account>& m_accounts;
};
