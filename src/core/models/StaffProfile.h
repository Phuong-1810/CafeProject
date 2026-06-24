#pragma once
#include <utility>

#include <QString>

/**
 * @brief Hồ sơ nhân viên trong dữ liệu nghiệp vụ.
 *
 * StaffProfile khác Employee. Employee là user/actor đăng nhập, còn StaffProfile
 * là dữ liệu nhân viên để quản lý hồ sơ và phân ca.
 */
class StaffProfile {
public:
    StaffProfile() = default;

    StaffProfile(int staffId, QString username, QString fullName, QString phone,
                 QString position, QString hireDate, bool active = true)
        : m_staffId(staffId), m_username(std::move(username)), m_fullName(std::move(fullName)),
          m_phone(std::move(phone)), m_position(std::move(position)),
          m_hireDate(std::move(hireDate)), m_active(active) {}

    int staffId() const { return m_staffId; }
    QString username() const { return m_username; }
    QString fullName() const { return m_fullName; }
    QString phone() const { return m_phone; }
    QString position() const { return m_position; }
    QString hireDate() const { return m_hireDate; }
    bool isActive() const { return m_active; }

    void updateInfo(const QString& fullName, const QString& phone, const QString& position) {
        m_fullName = fullName;
        m_phone = phone;
        m_position = position;
    }

    void activate() { m_active = true; }
    void deactivate() { m_active = false; }

private:
    int m_staffId{0};
    QString m_username;
    QString m_fullName;
    QString m_phone;
    QString m_position;
    QString m_hireDate;
    bool m_active{true};
};
