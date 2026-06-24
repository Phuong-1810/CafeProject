#include "core/managers/PaymentManager.h"
#include <QDateTime>

PaymentManager::PaymentManager(QVector<Payment>& payments, QVector<Order>& orders, QVector<CafeTable>& tables, PromotionManager& promotionManager)
    : m_payments(payments), m_orders(orders), m_tables(tables), m_promotionManager(promotionManager) {}

Payment* PaymentManager::checkout(int tableId,
                                  const QString& method,
                                  const QString& promotionCode,
                                  const QString& customerName,
                                  QString* errorMessage) {
    Order* order = nullptr;
    for (auto& o : m_orders) if (o.tableId() == tableId && o.status() == OrderStatus::Open) { order = &o; break; }
    if (!order) { if (errorMessage) *errorMessage = QStringLiteral("Bàn chưa có order đang mở."); return nullptr; }
    if (order->items().isEmpty()) { if (errorMessage) *errorMessage = QStringLiteral("Order chưa có món."); return nullptr; }

    const double total = order->total();
    const double discount = m_promotionManager.discountAmount(promotionCode, total);
    const double finalAmount = total - discount;
    const int paymentId = nextPaymentId();
    const QString paidAt = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

    // Lưu method/customerName ở Payment thay vì chỉ hiển thị trên UI để báo cáo
    // có thể thống kê tiền mặt, chuyển khoản, ví điện tử và khách thanh toán.
    m_payments.push_back(Payment(paymentId, order->id(), method, total, discount,
                                 finalAmount, paidAt, promotionCode.toUpper(),
                                 customerName.trimmed()));
    order->markPaid(paidAt, promotionCode.toUpper(), finalAmount);

    for (auto& table : m_tables) if (table.id() == tableId) { table.setEmpty(); break; }
    return &m_payments.last();
}

const QVector<Payment>& PaymentManager::payments() const { return m_payments; }
int PaymentManager::nextPaymentId() const { int id = 1; for (const auto& p : m_payments) id = qMax(id, p.id()+1); return id; }
