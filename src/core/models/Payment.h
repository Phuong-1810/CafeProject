#pragma once
#include <utility>

#include <QString>

/**
 * @brief Thông tin thanh toán của một order.
 *
 * Payment được tách riêng khỏi Order vì một order chỉ mô tả các món đã gọi,
 * còn Payment mô tả nghiệp vụ thu tiền: phương thức thanh toán, số tiền giảm,
 * thời điểm thu và tên khách hàng. Cách tách này giúp báo cáo doanh thu không
 * phải đọc trực tiếp từ Order và dễ mở rộng thêm nhiều phương thức thanh toán.
 */
class Payment {
public:
    Payment() = default;

    /**
     * @brief Tạo bản ghi thanh toán đầy đủ.
     * @param customerName Tên khách thanh toán. Cho phép rỗng để dùng cho khách lẻ.
     */
    Payment(int id, int orderId, QString method, double beforeDiscount,
            double discountAmount, double finalAmount, QString paidAt,
            QString promotionCode, QString customerName = {})
        : m_id(id), m_orderId(orderId), m_method(std::move(method)),
          m_beforeDiscount(beforeDiscount), m_discountAmount(discountAmount),
          m_finalAmount(finalAmount), m_paidAt(std::move(paidAt)),
          m_promotionCode(std::move(promotionCode)),
          m_customerName(std::move(customerName)) {}

    int id() const { return m_id; }
    int orderId() const { return m_orderId; }
    QString method() const { return m_method; }
    double beforeDiscount() const { return m_beforeDiscount; }
    double discountAmount() const { return m_discountAmount; }
    double finalAmount() const { return m_finalAmount; }
    QString paidAt() const { return m_paidAt; }
    QString promotionCode() const { return m_promotionCode; }
    QString customerName() const { return m_customerName; }

private:
    int m_id{0};
    int m_orderId{0};
    QString m_method;
    double m_beforeDiscount{0.0};
    double m_discountAmount{0.0};
    double m_finalAmount{0.0};
    QString m_paidAt;
    QString m_promotionCode;
    QString m_customerName;
};
