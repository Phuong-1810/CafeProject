#pragma once

#include <QVector>
#include <QString>
#include "core/models/Customer.h"

class CustomerManager {
public:
    explicit CustomerManager(QVector<Customer>& customers);

    Customer* findByPhone(const QString& phone);
    
    // Add a new customer or update existing
    Customer* addOrUpdateCustomer(const QString& phone, const QString& name);
    
    // Convert points to discount amount (e.g., 1 point = 1000 VND)
    double pointsToDiscount(int points) const;

    const QVector<Customer>& customers() const;

private:
    QVector<Customer>& m_customers;
};
