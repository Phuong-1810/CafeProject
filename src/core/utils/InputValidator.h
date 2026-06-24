#pragma once

#include <QString>

/**
 * @brief Nhóm hàm kiểm tra dữ liệu người dùng trước khi đưa vào model/storage.
 *
 * Vì bản demo lưu dữ liệu bằng file text có ký tự phân tách '|', mọi chuỗi nhập
 * từ UI cần được kiểm tra để tránh làm vỡ cấu trúc file. Lớp này được tách riêng
 * thay vì viết rải rác trong UI để toàn bộ chương trình dùng chung một quy tắc.
 */
class InputValidator {
public:
    /** @brief Ký tự phân tách record trong FileStorage. */
    static constexpr QChar FieldSeparator{'|'};

    /**
     * @brief Kiểm tra chuỗi có thể lưu an toàn vào file text hay không.
     * @param value Chuỗi cần kiểm tra.
     * @param fieldName Tên trường để tạo thông báo lỗi dễ hiểu.
     * @param errorMessage Nơi nhận thông báo lỗi, có thể truyền nullptr.
     * @param allowEmpty Cho phép chuỗi rỗng hay không.
     * @return true nếu hợp lệ.
     */
    static bool validateTextField(const QString& value,
                                  const QString& fieldName,
                                  QString* errorMessage = nullptr,
                                  bool allowEmpty = false) {
        const QString trimmed = value.trimmed();

        if (!allowEmpty && trimmed.isEmpty()) {
            if (errorMessage) *errorMessage = fieldName + " không được bỏ trống.";
            return false;
        }

        // FileStorage dùng '|' làm dấu phân cách. Nếu cho nhập ký tự này, lần
        // sau load dữ liệu sẽ bị lệch cột, nên chặn ngay ở tầng input.
        if (trimmed.contains(FieldSeparator)) {
            if (errorMessage) *errorMessage = fieldName + " không được chứa ký tự '|'.";
            return false;
        }

        // Chặn xuống dòng vì mỗi object được lưu trên một dòng text.
        if (trimmed.contains('\n') || trimmed.contains('\r')) {
            if (errorMessage) *errorMessage = fieldName + " không được xuống dòng.";
            return false;
        }

        return true;
    }

    /** @brief Kiểm tra username đơn giản cho tài khoản đăng nhập demo. */
    static bool validateUsername(const QString& username, QString* errorMessage = nullptr) {
        if (!validateTextField(username, "Username", errorMessage, false)) return false;
        const QString u = username.trimmed();
        if (u.contains(' ')) {
            if (errorMessage) *errorMessage = "Username không nên chứa khoảng trắng.";
            return false;
        }
        return true;
    }
};
