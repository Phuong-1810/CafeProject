#include "core/managers/StaffManager.h"

StaffManager::StaffManager(QVector<StaffProfile>& staffProfiles) : m_staffProfiles(staffProfiles) {}

bool StaffManager::addStaff(const StaffProfile& staff) {
    if (findById(staff.staffId())) return false;
    m_staffProfiles.push_back(staff);
    return true;
}

bool StaffManager::updateStaff(int staffId, const QString& fullName, const QString& phone, const QString& position) {
    if (auto* staff = findById(staffId)) {
        staff->updateInfo(fullName, phone, position);
        return true;
    }
    return false;
}

bool StaffManager::deactivateStaff(int staffId) {
    if (auto* staff = findById(staffId)) { staff->deactivate(); return true; }
    return false;
}

bool StaffManager::activateStaff(int staffId) {
    if (auto* staff = findById(staffId)) { staff->activate(); return true; }
    return false;
}

StaffProfile* StaffManager::findById(int staffId) {
    for (auto& staff : m_staffProfiles) if (staff.staffId() == staffId) return &staff;
    return nullptr;
}

const StaffProfile* StaffManager::findById(int staffId) const {
    for (const auto& staff : m_staffProfiles) if (staff.staffId() == staffId) return &staff;
    return nullptr;
}

int StaffManager::nextStaffId() const {
    int id = 1;
    for (const auto& staff : m_staffProfiles) id = qMax(id, staff.staffId() + 1);
    return id;
}

const QVector<StaffProfile>& StaffManager::staffProfiles() const { return m_staffProfiles; }
