#pragma once

#include <QWidget>
#include "core/managers/CafeSystem.h"

class QLineEdit;

/**
 * @brief Màn hình đăng nhập tiếng Việt.
 */
class LoginWindow : public QWidget {
    Q_OBJECT
public:
    explicit LoginWindow(CafeSystem& system, QWidget* parent = nullptr);

private slots:
    void onLoginClicked();
    void onClearClicked();

private:
    CafeSystem& m_system;
    QLineEdit* m_usernameEdit{nullptr};
    QLineEdit* m_passwordEdit{nullptr};
};
