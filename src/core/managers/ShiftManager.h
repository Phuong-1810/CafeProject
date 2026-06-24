#pragma once
#include <QVector>
#include "core/models/Shift.h"
#include "core/models/StaffProfile.h"

/**
 * @brief Quản lý ca làm và liên kết ca với StaffProfile.
 *
 * Ca làm là dữ liệu quản trị, không phải dữ liệu đăng nhập. Vì vậy ShiftManager
 * chỉ nhận staffId của StaffProfile, còn Account/Admin/Employee chỉ quyết định
 * ai có quyền tạo, sửa hoặc xem ca làm.
 */
class ShiftManager {
public:
    ShiftManager(QVector<Shift>& shifts, QVector<StaffProfile>& staffProfiles);
    bool createShift(int staffId, const QString& date, const QString& start, const QString& end);
    bool updateShift(int shiftId, int staffId, const QString& date, const QString& start, const QString& end, ShiftStatus status);
    bool deleteShift(int shiftId);
    bool cancelShift(int shiftId);
    bool checkIn(int shiftId, int staffId);
    bool checkOut(int shiftId, int staffId);
    QVector<Shift> getMyShifts(int staffId) const;
    const QVector<Shift>& shifts() const;
    Shift* findShiftById(int shiftId);
private:
    QVector<Shift>& m_shifts;
    QVector<StaffProfile>& m_staffProfiles;
    int nextShiftId() const;
    bool staffExists(int staffId) const;
};
