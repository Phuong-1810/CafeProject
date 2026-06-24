#pragma once
#include <utility>

#include <QString>

/**
 * @brief Hóa đơn được tạo sau khi thanh toán.
 */
class Invoice {
public:
    Invoice() = default;
    Invoice(int id, int orderId, int paymentId, QString invoiceNo, QString createdAt, double total)
        : m_id(id), m_orderId(orderId), m_paymentId(paymentId), m_invoiceNo(std::move(invoiceNo)),
          m_createdAt(std::move(createdAt)), m_total(total) {}

    int id() const { return m_id; }
    int orderId() const { return m_orderId; }
    int paymentId() const { return m_paymentId; }
    QString invoiceNo() const { return m_invoiceNo; }
    QString createdAt() const { return m_createdAt; }
    double total() const { return m_total; }

private:
    int m_id{0};
    int m_orderId{0};
    int m_paymentId{0};
    QString m_invoiceNo;
    QString m_createdAt;
    double m_total{0.0};
};
