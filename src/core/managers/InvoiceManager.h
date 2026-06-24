#pragma once
#include <QVector>
#include "core/models/Invoice.h"
#include "core/models/Order.h"
#include "core/models/Payment.h"

/** @brief Tạo và tra cứu hóa đơn sau thanh toán. */
class InvoiceManager {
public:
    explicit InvoiceManager(QVector<Invoice>& invoices);
    Invoice createInvoice(const Order& order, const Payment& payment);
    const QVector<Invoice>& invoices() const;
private:
    QVector<Invoice>& m_invoices;
    int nextInvoiceId() const;
};
