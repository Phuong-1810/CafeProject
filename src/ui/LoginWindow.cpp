#include "ui/LoginWindow.h"
#include "ui/DashboardWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>
#include <QPixmap>

LoginWindow::LoginWindow(CafeSystem& system, QWidget* parent) : QWidget(parent), m_system(system) {
    setWindowTitle("Đăng nhập - Quản lý quán cà phê");
    setMinimumSize(560, 380);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(34, 28, 34, 28);
    root->setSpacing(16);

    auto* logoLabel = new QLabel;
    QPixmap logo(":/logo.png");
    if (!logo.isNull()) {
        logoLabel->setPixmap(logo.scaled(120, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        logoLabel->setAlignment(Qt::AlignCenter);
        root->addWidget(logoLabel);
    }

    auto* title = new QLabel("HỆ THỐNG QUẢN LÝ QUÁN CÀ PHÊ");
    title->setObjectName("titleLabel");
    title->setAlignment(Qt::AlignCenter);
    root->addWidget(title);

    auto* groupLabel = new QLabel("Thực hiện bởi: Nhóm 8");
    groupLabel->setAlignment(Qt::AlignCenter);
    groupLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #1D4ED8; margin-bottom: 15px;");
    root->addWidget(groupLabel);

    // Không hiển thị tài khoản mẫu trên UI để giao diện đăng nhập nhìn sạch hơn.
    // Tài khoản demo được ghi trong README, còn người dùng phải tự nhập ở đây.
    root->addWidget(new QLabel("Tài khoản"));
    m_usernameEdit = new QLineEdit;
    root->addWidget(m_usernameEdit);

    root->addWidget(new QLabel("Mật khẩu"));
    m_passwordEdit = new QLineEdit;
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    root->addWidget(m_passwordEdit);

    auto* buttons = new QHBoxLayout;
    auto* loginBtn = new QPushButton("Đăng nhập");
    loginBtn->setObjectName("successButton");
    auto* clearBtn = new QPushButton("Xóa nhập liệu");
    clearBtn->setObjectName("secondaryButton");
    buttons->addWidget(loginBtn);
    buttons->addWidget(clearBtn);
    root->addLayout(buttons);

    connect(loginBtn, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    connect(clearBtn, &QPushButton::clicked, this, &LoginWindow::onClearClicked);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginWindow::onLoginClicked);
}

void LoginWindow::onLoginClicked() {
    const auto result = m_system.auth().login(m_usernameEdit->text().trimmed(), m_passwordEdit->text());
    if (!result.success) {
        QMessageBox::warning(this, "Đăng nhập thất bại", result.message);
        m_passwordEdit->clear();
        m_passwordEdit->setFocus();
        return;
    }

    auto* dashboard = new DashboardWindow(m_system, result.role, result.staffId, result.fullName);
    dashboard->show();
    close();
}

void LoginWindow::onClearClicked() {
    m_usernameEdit->clear();
    m_passwordEdit->clear();
    m_usernameEdit->setFocus();
}
