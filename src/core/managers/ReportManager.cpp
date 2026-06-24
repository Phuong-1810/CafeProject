#include "core/managers/ReportManager.h"

ReportManager::ReportManager(QVector<Payment>& payments) : m_payments(payments) {}
double ReportManager::totalRevenue() const { double sum = 0.0; for (const auto& p : m_payments) sum += p.finalAmount(); return sum; }
int ReportManager::paymentCount() const { return m_payments.size(); }
