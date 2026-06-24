#include "core/managers/PromotionManager.h"

PromotionManager::PromotionManager(QVector<Promotion>& promotions) : m_promotions(promotions) {}

bool PromotionManager::addPromotion(const QString& code, const QString& name, int percent, double minOrderValue) {
    if (findByCode(code)) return false;
    m_promotions.push_back(Promotion(nextPromotionId(), code.toUpper(), name, percent, minOrderValue, true));
    return true;
}

bool PromotionManager::updatePromotion(int promotionId, const QString& code, const QString& name,
                                       int percent, double minOrderValue, bool active) {
    const QString normalizedCode = code.trimmed().toUpper();
    for (const auto& promo : m_promotions) {
        if (promo.id() != promotionId && promo.code().compare(normalizedCode, Qt::CaseInsensitive) == 0) {
            return false;
        }
    }

    if (auto* promo = findById(promotionId)) {
        promo->update(normalizedCode, name.trimmed(), percent, minOrderValue, active);
        return true;
    }
    return false;
}

bool PromotionManager::deletePromotion(int promotionId) {
    for (int i = 0; i < m_promotions.size(); ++i) if (m_promotions[i].id() == promotionId) { m_promotions.removeAt(i); return true; }
    return false;
}

Promotion* PromotionManager::findById(int promotionId) {
    for (auto& p : m_promotions) if (p.id() == promotionId) return &p;
    return nullptr;
}

Promotion* PromotionManager::findByCode(const QString& code) {
    for (auto& p : m_promotions) if (p.code().compare(code, Qt::CaseInsensitive) == 0) return &p;
    return nullptr;
}

double PromotionManager::discountAmount(const QString& code, double total) const {
    if (code.trimmed().isEmpty()) return 0.0;
    for (const auto& p : m_promotions) if (p.code().compare(code, Qt::CaseInsensitive) == 0) return p.discountAmount(total);
    return 0.0;
}

const QVector<Promotion>& PromotionManager::promotions() const { return m_promotions; }
int PromotionManager::nextPromotionId() const { int id = 1; for (const auto& p : m_promotions) id = qMax(id, p.id()+1); return id; }
