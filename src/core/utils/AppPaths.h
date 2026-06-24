#pragma once

#include <QCoreApplication>
#include <QDir>
#include <QString>

/**
 * @brief Chuẩn hóa các đường dẫn dùng chung của ứng dụng.
 *
 * Nếu dùng chuỗi "data" trực tiếp, dữ liệu sẽ phụ thuộc thư mục đang đứng khi
 * chạy lệnh. Trên Windows/Linux, người dùng có thể chạy app từ project root,
 * từ thư mục build hoặc double click exe. Helper này giúp data luôn ưu tiên nằm
 * ở thư mục project/data khi exe đang nằm trong build/, nhờ đó tắt/mở app không
 * bị tạo nhầm build/data.
 */
class AppPaths {
public:
    /**
     * @brief Trả về thư mục data ổn định cho môi trường demo.
     *
     * Khi exe nằm trong build, build_debug hoặc build_asan, dữ liệu được đặt ở
     * ../data để cùng cấp với src/resources. Nếu exe được deploy sang nơi khác,
     * dữ liệu sẽ nằm cạnh exe để dễ đóng gói.
     */
    static QString dataDir() {
        QDir appDir(QCoreApplication::applicationDirPath());
        const QString dirName = appDir.dirName().toLower();
        if (dirName == "build" || dirName == "build_debug" || dirName == "build_asan") {
            appDir.cdUp();
            return appDir.absoluteFilePath("data");
        }
        return appDir.absoluteFilePath("data");
    }
};
