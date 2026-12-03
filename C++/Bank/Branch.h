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

    void loadBank(const std::string& filename);
    void saveBank(const std::string& filename) const;

protected:
    std::vector<std::unique_ptr<Account::Base>> m_accounts;

    static void printStatement(const Account::Base&);
    Account::Base& findAccount(int ID) const;
    int addAccount(std::unique_ptr<Account::Base>&);
    void clearAccounts();
};

#endif