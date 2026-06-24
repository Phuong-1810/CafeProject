#pragma once
#include <utility>

#include <QString>
#include "core/models/Enums.h"

/**
 * @brief Ca làm được gán cho StaffProfile.
 *
 * Shift chỉ biểu diễn ca làm của nhân viên bán hàng. Admin có quyền quản lý
 * ca làm nhưng không mặc định có ca làm cá nhân trong dashboard.
 */
class Shift {
public:
    Shift() = default;

    Shift(int id, int staffId, QString workDate, QString startTime, QString endTime,
          ShiftStatus status = ShiftStatus::Scheduled, QString note = {})
        : m_id(id), m_staffId(staffId), m_workDate(std::move(workDate)),
          m_startTime(std::move(startTime)), m_endTime(std::move(endTime)),
          m_status(status), m_note(std::move(note)) {}

    int id() const { return m_id; }
    int staffId() const { return m_staffId; }
    QString workDate() const { return m_workDate; }
    QString startTime() const { return m_startTime; }
    QString endTime() const { return m_endTime; }
    ShiftStatus status() const { return m_status; }
    QString note() const { return m_note; }

    void assignToStaff(int staffId) { m_staffId = staffId; }
    void updateTime(const QString& date, const QString& start, const QString& end) {
        m_workDate = date; m_startTime = start; m_endTime = end;
    }
    void markWorking() { m_status = ShiftStatus::Working; }
    void markCompleted() { m_status = ShiftStatus::Completed; }
    void cancel() { m_status = ShiftStatus::Cancelled; }
    void markAbsent() { m_status = ShiftStatus::Absent; }
    void setNote(const QString& note) { m_note = note; }
    bool isOfStaff(int staffId) const { return m_staffId == staffId; }

private:
    int m_id{0};
    int m_staffId{0};
    QString m_workDate;
    QString m_startTime;
    QString m_endTime;
    ShiftStatus m_status{ShiftStatus::Scheduled};
    QString m_note;
};
