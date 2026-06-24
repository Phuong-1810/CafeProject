#include "core/managers/AccountManager.h"

AccountManager::AccountManager(QVector<Account>& accounts) : m_accounts(accounts) {}

bool AccountManager::addAccount(const Account& account) {
    if (findByUsername(account.username())) return false;
    if (staffHasAccount(account.staffId())) return false;
    m_accounts.push_back(account);
    return true;
}

bool AccountManager::deleteAccount(const QString& username) {
    for (int i = 0; i < m_accounts.size(); ++i) {
        if (m_accounts[i].username() == username) { m_accounts.removeAt(i); return true; }
    }
    return false;
}

bool AccountManager::setActive(const QString& username, bool active) {
    if (auto* acc = findByUsername(username)) { acc->setActive(active); return true; }
    return false;
}

Account* AccountManager::findByUsername(const QString& username) {
    for (auto& acc : m_accounts) if (acc.username().compare(username, Qt::CaseInsensitive) == 0) return &acc;
    return nullptr;
}

const Account* AccountManager::findByUsername(const QString& username) const {
    for (const auto& acc : m_accounts) if (acc.username().compare(username, Qt::CaseInsensitive) == 0) return &acc;
    return nullptr;
}

Account* AccountManager::findByStaffId(int staffId) {
    for (auto& acc : m_accounts) if (acc.staffId() == staffId) return &acc;
    return nullptr;
}

const Account* AccountManager::findByStaffId(int staffId) const {
    for (const auto& acc : m_accounts) if (acc.staffId() == staffId) return &acc;
    return nullptr;
}

bool AccountManager::staffHasAccount(int staffId) const {
    return findByStaffId(staffId) != nullptr;
}

int AccountManager::nextAccountId() const {
    int id = 1;
    for (const auto& acc : m_accounts) id = qMax(id, acc.id() + 1);
    return id;
}

const QVector<Account>& AccountManager::accounts() const { return m_accounts; }
