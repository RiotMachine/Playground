#ifndef BRANCH_H
#define BRANCH_H

#include "Account.h"
#include <memory>
#include <string>
#include <vector>

class Branch
{
public:
    Branch() = default;

    void deposit (double amount, int acctID);
    void withdraw(double amount, int acctID);
    void transfer(double amount, int payerID, int payeeID);

    void printAllStatements() const;
    void applyMonthlyUpdates();

    int addAccount(std::unique_ptr<Account::Base>&);
    Account::Base& findAccount(int ID) const;
    void saveBank(const std::string& filename) const;
    void loadBank(const std::string& filename);

protected:
    std::vector<std::unique_ptr<Account::Base>> m_accounts;

    void clearAccounts();
    void printStatement(const Account::Base&) const;
};

#endif