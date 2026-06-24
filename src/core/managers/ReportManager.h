#pragma once
#include <QVector>
#include "core/models/Payment.h"

/** @brief Đọc dữ liệu thanh toán để thống kê doanh thu. */
class ReportManager {
public:
    explicit ReportManager(QVector<Payment>& payments);
    double totalRevenue() const;
    int paymentCount() const;
private:
    QVector<Payment>& m_payments;
};
