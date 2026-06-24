#include "ui/DashboardWindow.h"
#include "ui/SaleWindow.h"
#include "ui/AdminManagementWindow.h"
#include "ui/LoginWindow.h"
#include <QWidget>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

DashboardWindow::DashboardWindow(CafeSystem& system, Role role, int staffId, const QString& fullName, QWidget* parent)
    : QMainWindow(parent), m_system(system), m_role(role), m_staffId(staffId), m_fullName(fullName) {
    setWindowTitle("Dashboard - Quản lý quán cà phê");
    setMinimumSize(920, 560);

    auto* central = new QWidget;
    auto* root = new QVBoxLayout(central);
    root->setContentsMargins(28, 24, 28, 24);
    root->setSpacing(18);

    auto* title = new QLabel(QString("Xin chào, %1").arg(m_fullName));
    title->setObjectName("titleLabel");
    title->setAlignment(Qt::AlignCenter);
    root->addWidget(title);

    auto* roleText = new QLabel(role == Role::Admin
                                ? "Vai trò: Admin - quản lý hệ thống và dữ liệu"
                                : "Vai trò: Employee - bán hàng và xem ca cá nhân");
    roleText->setAlignment(Qt::AlignCenter);
    root->addWidget(roleText);

    auto* grid = new QGridLayout;
    grid->setHorizontalSpacing(18);
    grid->setVerticalSpacing(18);

    auto* saleBtn = new QPushButton("Bán hàng / Đặt món");
    saleBtn->setMinimumSize(240, 76);
    saleBtn->setObjectName("successButton");
    grid->addWidget(saleBtn, 0, 0);
    connect(saleBtn, &QPushButton::clicked, this, &DashboardWindow::openSaleWindow);

    if (role == Role::Admin) {
        auto* adminBtn = new QPushButton("Quản trị hệ thống");
        adminBtn->setMinimumSize(240, 76);
        grid->addWidget(adminBtn, 0, 1);
        connect(adminBtn, &QPushButton::clicked, this, &DashboardWindow::openAdminWindow);
    } else {
        auto* shiftBtn = new QPushButton("Xem ca làm cá nhân");
        shiftBtn->setMinimumSize(240, 76);
        grid->addWidget(shiftBtn, 0, 1);
        connect(shiftBtn, &QPushButton::clicked, this, &DashboardWindow::showMyShifts);
    }

    root->addLayout(grid);
    root->addStretch();

    auto* logoutBtn = new QPushButton("Đăng xuất");
    logoutBtn->setObjectName("secondaryButton");
    logoutBtn->setMinimumWidth(180);
    root->addWidget(logoutBtn, 0, Qt::AlignRight);
    connect(logoutBtn, &QPushButton::clicked, this, &DashboardWindow::logout);

    setCentralWidget(central);
}

void DashboardWindow::openSaleWindow() {
    auto* sale = new SaleWindow(m_system, m_staffId, this);
    sale->setAttribute(Qt::WA_DeleteOnClose);
    sale->show();
}

void DashboardWindow::openAdminWindow() {
    auto* admin = new AdminManagementWindow(m_system, this);
    admin->setAttribute(Qt::WA_DeleteOnClose);
    admin->show();
}

void DashboardWindow::showMyShifts() {
    const auto shifts = m_system.shifts().getMyShifts(m_staffId);
    QString msg;
    for (const auto& s : shifts) {
        msg += QString("- %1: %2 - %3\n").arg(s.workDate(), s.startTime(), s.endTime());
    }
    if (msg.isEmpty()) msg = "Chưa có ca làm.";
    QMessageBox::information(this, "Ca làm cá nhân", msg);
}

void DashboardWindow::logout() {
    m_system.saveAll();
    auto* login = new LoginWindow(m_system);
    login->show();
    close();
}
