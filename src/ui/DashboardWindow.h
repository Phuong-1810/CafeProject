#pragma once

#include <QMainWindow>
#include "core/models/Enums.h"
#include "core/managers/CafeSystem.h"

/**
 * @brief Dashboard phân quyền cho Admin và Employee.
 *
 * Admin chỉ thấy chức năng bán hàng và quản trị. Chức năng xem ca cá nhân
 * chỉ dành cho Employee để tránh hiểu nhầm Admin cũng có ca làm.
 */
class DashboardWindow : public QMainWindow {
    Q_OBJECT
public:
    DashboardWindow(CafeSystem& system, Role role, int staffId, const QString& fullName, QWidget* parent = nullptr);

private slots:
    void openSaleWindow();
    void openAdminWindow();
    void showMyShifts();
    void logout();

private:
    CafeSystem& m_system;
    Role m_role;
    int m_staffId;
    QString m_fullName;
};
