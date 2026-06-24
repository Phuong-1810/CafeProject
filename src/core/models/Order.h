#pragma once
#include <utility>

#include <QString>
#include <QVector>
#include "core/models/Enums.h"
#include "core/models/OrderItem.h"

/**
 * @brief Phiếu gọi món/hóa đơn đang mở của một bàn.
 */
class Order {
public:
    Order() = default;
    Order(int id, int tableId, QString checkIn)
        : m_id(id), m_tableId(tableId), m_checkIn(std::move(checkIn)) {}

    int id() const { return m_id; }
    int tableId() const { return m_tableId; }
    QString checkIn() const { return m_checkIn; }
    QString checkOut() const { return m_checkOut; }
    OrderStatus status() const { return m_status; }
    QString promotionCode() const { return m_promotionCode; }
    double totalPaid() const { return m_totalPaid; }

    QVector<OrderItem>& items() { return m_items; }
    const QVector<OrderItem>& items() const { return m_items; }

    double total() const {
        double sum = 0.0;
        for (const auto& item : m_items) sum += item.subtotal();
        return sum;
    }

    void markPaid(const QString& checkOut, QString promotionCode, double totalPaid) {
        m_checkOut = checkOut;
        m_promotionCode = std::move(promotionCode);
        m_totalPaid = totalPaid;
        m_status = OrderStatus::Paid;
    }

    void cancel() { m_status = OrderStatus::Cancelled; }

private:
    int m_id{0};
    int m_tableId{0};
    QString m_checkIn;
    QString m_checkOut;
    OrderStatus m_status{OrderStatus::Open};
    QString m_promotionCode;
    double m_totalPaid{0.0};
    QVector<OrderItem> m_items;
};
