#include "core/managers/ShiftManager.h"

ShiftManager::ShiftManager(QVector<Shift>& shifts, QVector<StaffProfile>& staffProfiles)
    : m_shifts(shifts), m_staffProfiles(staffProfiles) {}

bool ShiftManager::createShift(int staffId, const QString& date, const QString& start, const QString& end) {
    if (!staffExists(staffId)) return false;
    m_shifts.push_back(Shift(nextShiftId(), staffId, date, start, end));
    return true;
}

bool ShiftManager::updateShift(int shiftId, int staffId, const QString& date, const QString& start, const QString& end, ShiftStatus status) {
    if (!staffExists(staffId)) return false;
    if (auto* s = findShiftById(shiftId)) {
        s->assignToStaff(staffId);
        s->updateTime(date, start, end);
        // Dùng enum status thay vì chuỗi để tránh file data có nhiều cách viết trạng thái.
        switch (status) {
        case ShiftStatus::Working: s->markWorking(); break;
        case ShiftStatus::Completed: s->markCompleted(); break;
        case ShiftStatus::Cancelled: s->cancel(); break;
        case ShiftStatus::Absent: s->markAbsent(); break;
        default: *s = Shift(shiftId, staffId, date, start, end); break;
        }
        return true;
    }
    return false;
}

bool ShiftManager::deleteShift(int shiftId) {
    for (int i = 0; i < m_shifts.size(); ++i) {
        if (m_shifts[i].id() == shiftId) { m_shifts.removeAt(i); return true; }
    }
    return false;
}

bool ShiftManager::cancelShift(int shiftId) { for (auto& s : m_shifts) if (s.id() == shiftId) { s.cancel(); return true; } return false; }
bool ShiftManager::checkIn(int shiftId, int staffId) { for (auto& s : m_shifts) if (s.id() == shiftId && s.staffId() == staffId) { s.markWorking(); return true; } return false; }
bool ShiftManager::checkOut(int shiftId, int staffId) { for (auto& s : m_shifts) if (s.id() == shiftId && s.staffId() == staffId) { s.markCompleted(); return true; } return false; }

QVector<Shift> ShiftManager::getMyShifts(int staffId) const { QVector<Shift> r; for (const auto& s : m_shifts) if (s.staffId() == staffId) r.push_back(s); return r; }
const QVector<Shift>& ShiftManager::shifts() const { return m_shifts; }
Shift* ShiftManager::findShiftById(int shiftId) { for (auto& s : m_shifts) if (s.id() == shiftId) return &s; return nullptr; }
int ShiftManager::nextShiftId() const { int id = 1; for (const auto& s : m_shifts) id = qMax(id, s.id()+1); return id; }
bool ShiftManager::staffExists(int staffId) const { for (const auto& st : m_staffProfiles) if (st.staffId() == staffId && st.isActive()) return true; return false; }
