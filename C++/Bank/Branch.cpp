#include "Account.h"
#include "Branch.h"
#include "Exception.h"
#include "Transaction.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

void Branch::deposit(double amount, int acctID)
{
    if (amount <= 0) 
        throw Exception::InvalidAmount("Deposit amount must be positive.");
    Account::Base& acct{ findAccount(acctID) };
    acct.balance += amount;
    acct.history.push_back({ Transaction::Deposit, amount, "" });
}
void Branch::withdraw(double amount, int acctID)
{
    if (amount <= 0)
        throw Exception::InvalidAmount("Withdrawal amount must be positive.");
    Account::Base& acct{ findAccount(acctID) };
    if (acct.lacks(amount))
        throw Exception::InsufficientFunds("Insufficient funds for withdrawal.");
    acct.balance -= amount;
    acct.history.push_back({ Transaction::Withdrawal, amount, "" });
}
void Branch::transfer(double amount, int payerID, int payeeID)
{
    if (amount <= 0)
        throw Exception::InvalidAmount("Transfer amount must be positive.");
    Account::Base& payer{ findAccount(payerID) };
    if (payer.lacks(amount))
        throw Exception::InsufficientFunds("Insufficient funds for withdrawal.");
    Account::Base& payee{ findAccount(payeeID) };
    payer.balance -= amount;
    payee.balance += amount;
    payer.history.push_back(
        { Transaction::TransferOut, amount, "transfer to " + payee.ownerName }
    );
    payee.history.push_back(
        { Transaction::TransferIn, amount, "transfer from " + payer.ownerName }
    );
}

void Branch::printAllStatements() const
{
    for (const auto& ptr : m_accounts)
        printStatement(*ptr);
}
void Branch::applyMonthlyUpdates()
{
    for (const auto& ptr : m_accounts)
        ptr->monthlyUpdate();
}

int Branch::addAccount(std::unique_ptr<Account::Base>& acct)
{
    int id = acct->ID;
    m_accounts.push_back(std::move(acct));
    return id;
}
Account::Base& Branch::findAccount(int searchID) const
{
    auto it = std::find_if(
        m_accounts.begin(), m_accounts.end(),
        [searchID](const std::unique_ptr<Account::Base>& a)
          { return a->ID == searchID; }
    );
    if (it == m_accounts.end())
        throw Exception::AccountNotFound(
            "No account with ID " + std::to_string(searchID)
    );
    return **it;
}
void Branch::saveBank(const std::string& filename) const
{
    std::ofstream file{ filename };
        if (!file)
            throw Exception::FileIO("Could not open " + filename);
        for (const auto& ptr : m_accounts)
        {
            file << *ptr << '\n';
            for (const auto& tx : ptr->history)
                file << tx << '\n';
            file << '\n';
        }
    }
void Branch::loadBank(const std::string& filename)
{
    std::ifstream file{ filename };
    if (!file)
        throw Exception::FileIO("Could not open " + filename);
    clearAccounts();
    std::string line;
    std::unique_ptr<Account::Base> acctPtr{ };
    while (std::getline(file, line)) 
    {
        if (line.find("ACCOUNT|") == 0)
            acctPtr = Account::deserialize(line);
        else if (acctPtr && line.find("TX|") == 0)
            acctPtr->history.push_back(Transaction::deserializeRecord(line));
        else if (acctPtr)
        {
            addAccount(acctPtr);
            acctPtr = nullptr;
        }
    }
    if (acctPtr)
        addAccount(acctPtr);
}

void Branch::clearAccounts()
{
    m_accounts.clear();
}

void Branch::printStatement(const Account::Base& acct) const
{
    std::cout << acct << '\n';
    for (const auto& record : acct.history)
        std::cout << "  " << record << '\n';
}