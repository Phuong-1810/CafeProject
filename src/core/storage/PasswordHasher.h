#pragma once

#include <QString>
#include <QCryptographicHash>

/**
 * @brief Utility mã hóa mật khẩu bằng SHA-256 cho demo đồ án.
 */
class PasswordHasher {
public:
    /**
     * @brief Tạo hash SHA-256 từ mật khẩu đầu vào.
     * @param plainPassword Mật khẩu dạng rõ.
     * @return Chuỗi hash hex.
     */
    static QString hash(const QString& plainPassword) {
        return QString::fromLatin1(QCryptographicHash::hash(plainPassword.toUtf8(), QCryptographicHash::Sha256).toHex());
    }
};
