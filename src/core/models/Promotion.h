#pragma once
#include <utility>

#include <QString>

/**
 * @brief Chương trình khuyến mãi theo mã và phần trăm giảm giá.
 */
class Promotion {
public:
    Promotion() = default;
    Promotion(int id, QString code, QString name, int percent, double minOrderValue, bool active = true)
        : m_id(id), m_code(std::move(code)), m_name(std::move(name)),
          m_percent(percent), m_minOrderValue(minOrderValue), m_active(active) {}

    int id() const { return m_id; }
    QString code() const { return m_code; }
    QString name() const { return m_name; }
    int percent() const { return m_percent; }
    double minOrderValue() const { return m_minOrderValue; }
    bool isActive() const { return m_active; }

    bool isValidFor(double total) const { return m_active && total >= m_minOrderValue; }
    double discountAmount(double total) const { return isValidFor(total) ? total * m_percent / 100.0 : 0.0; }

    /**
     * @brief Cập nhật thông tin khuyến mãi từ màn hình quản trị.
     *
     * Method này nằm trong domain object để gom toàn bộ thay đổi trạng thái
     * của Promotion tại một nơi. UI không sửa trực tiếp từng biến private,
     * nhờ đó vẫn giữ nguyên tính đóng gói của OOP.
     */
    void update(const QString& code, const QString& name, int percent, double minOrderValue, bool active) {
        m_code = code;
        m_name = name;
        m_percent = percent;
        m_minOrderValue = minOrderValue;
        m_active = active;
    }

    void setActive(bool value) { m_active = value; }

private:
    int m_id{0};
    QString m_code;
    QString m_name;
    int m_percent{0};
    double m_minOrderValue{0.0};
    bool m_active{true};
};
