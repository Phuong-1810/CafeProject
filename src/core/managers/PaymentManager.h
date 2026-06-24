#pragma once
#include <QVector>
#include "core/models/Payment.h"
#include "core/models/Order.h"
#include "core/models/CafeTable.h"
#include "core/managers/PromotionManager.h"

/**
 * @brief Xử lý thanh toán order và cập nhật trạng thái bàn.
 *
 * PaymentManager là lớp nghiệp vụ, không phụ thuộc UI. SaleWindow chỉ truyền
 * tableId, phương thức thanh toán, mã khuyến mãi và tên khách; còn việc tìm
 * order mở, tính giảm giá, tạo Payment, đóng Order và giải phóng bàn nằm ở đây.
 */
class PaymentManager {
public:
    PaymentManager(QVector<Payment>& payments, QVector<Order>& orders, QVector<CafeTable>& tables, PromotionManager& promotionManager);

    /**
     * @brief Thanh toán order đang mở của một bàn.
     * @param customerName Tên khách hàng, có thể rỗng cho khách lẻ.
     */
    Payment* checkout(int tableId,
                      const QString& method,
                      const QString& promotionCode,
                      const QString& customerName = {},
                      QString* errorMessage = nullptr);
    const QVector<Payment>& payments() const;
private:
    QVector<Payment>& m_payments;
    QVector<Order>& m_orders;
    QVector<CafeTable>& m_tables;
    PromotionManager& m_promotionManager;
    int nextPaymentId() const;
};
