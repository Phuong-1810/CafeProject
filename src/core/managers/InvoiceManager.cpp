#include "core/managers/InvoiceManager.h"
#include <QDateTime>

InvoiceManager::InvoiceManager(QVector<Invoice>& invoices) : m_invoices(invoices) {}

Invoice InvoiceManager::createInvoice(const Order& order, const Payment& payment) {
    const int id = nextInvoiceId();
    const QString no = QString("HD%1").arg(id, 6, 10, QChar('0'));
    Invoice invoice(id, order.id(), payment.id(), no, QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"), payment.finalAmount());
    m_invoices.push_back(invoice);
    return invoice;
}

const QVector<Invoice>& InvoiceManager::invoices() const { return m_invoices; }
int InvoiceManager::nextInvoiceId() const { int id = 1; for (const auto& inv : m_invoices) id = qMax(id, inv.id()+1); return id; }
