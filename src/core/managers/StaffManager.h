#pragma once
#include <QVector>
#include "core/models/StaffProfile.h"

/**
 * @brief Quản lý hồ sơ nhân viên.
 *
 * StaffManager chỉ xử lý StaffProfile. Việc tạo tài khoản đăng nhập được phối
 * hợp cùng AccountManager ở tầng UI/Use-case.
 */
class StaffManager {
public:
    explicit StaffManager(QVector<StaffProfile>& staffProfiles);

    /** @brief Thêm hồ sơ nhân viên mới. */
    bool addStaff(const StaffProfile& staff);

    /** @brief Cập nhật họ tên, số điện thoại và vị trí nhân viên. */
    bool updateStaff(int staffId, const QString& fullName, const QString& phone, const QString& position);

    /** @brief Đánh dấu nhân viên nghỉ/ngừng làm. */
    bool deactivateStaff(int staffId);

    /** @brief Kích hoạt lại nhân viên. */
    bool activateStaff(int staffId);

    /** @brief Tìm nhân viên theo ID. */
    StaffProfile* findById(int staffId);
    const StaffProfile* findById(int staffId) const;

    /** @brief Sinh ID nhân viên tiếp theo. */
    int nextStaffId() const;

    /** @brief Danh sách hồ sơ nhân viên. */
    const QVector<StaffProfile>& staffProfiles() const;
private:
    QVector<StaffProfile>& m_staffProfiles;
};
