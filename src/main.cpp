#include <QApplication>
#include <QFile>
#include <QTextStream>
#include "core/managers/CafeSystem.h"
#include "ui/LoginWindow.h"

/**
 * @brief Điểm vào chính của ứng dụng Qt.
 */
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("CafeProjectQt");
    QApplication::setApplicationVersion("2.4.0");

    QFile styleFile(":/style.qss");
    if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&styleFile);
        app.setStyleSheet(in.readAll());
    }

    CafeSystem system;
    LoginWindow login(system);
    login.show();

    return app.exec();
}
