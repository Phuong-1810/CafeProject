#pragma once
#include <QVector>
#include "core/models/Promotion.h"

/** @brief Quản lý chương trình khuyến mãi. */
class PromotionManager {
public:
    explicit PromotionManager(QVector<Promotion>& promotions);
    bool addPromotion(const QString& code, const QString& name, int percent, double minOrderValue);

    /**
     * @brief Sửa khuyến mãi và kiểm tra trùng mã.
     *
     * Mã khuyến mãi được dùng trong màn hình bán hàng nên không thể sửa tự do
     * trên bảng UI. Manager sẽ kiểm tra mã trùng trước khi cập nhật để dữ liệu
     * promotions.txt luôn nhất quán.
     */
    bool updatePromotion(int promotionId, const QString& code, const QString& name,
                         int percent, double minOrderValue, bool active);

    bool deletePromotion(int promotionId);
    Promotion* findById(int promotionId);
    Promotion* findByCode(const QString& code);
    double discountAmount(const QString& code, double total) const;
    const QVector<Promotion>& promotions() const;
private:
    QVector<Promotion>& m_promotions;
    int nextPromotionId() const;
};
