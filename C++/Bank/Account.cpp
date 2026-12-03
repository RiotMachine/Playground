#include "Account.h"
#include "Exception.h"
#include "Transaction.h"
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <string_view>

namespace Account
{
    std::ostream& operator<<(std::ostream& out, const Type t)
    {
        switch (t)
        {
        case Type::Savings:     return out << "savings";
        case Type::Checking:    return out << "checking";
        case Type::MoneyMarket: return out << "money market";
        default:                return out << "???";
        }
    }
    Type deserializeType(std::string_view str)
    {
        if (str == "savings")      return Type::Savings;
        if (str == "checking")     return Type::Checking;
        if (str == "money market") return Type::MoneyMarket;
        return Type::max_types;
    }

    bool operator==(const Base& a, const Base& b) { return a.ID == b.ID; }
    std::ostream& operator<<(std::ostream& out, const Base& acct) 
    {
        out << "ACCOUNT|" << acct.type << '|' << acct.ID << '|'
            << acct.ownerName << '|' << acct.balance;
        return acct.serialize(out);
    }
    std::ostream& Savings::serialize(std::ostream& out) const
    {
        return out << '|' << monthlyInterestRate;
    }
    std::ostream& Checking::serialize(std::ostream& out) const
    {
        return out << '|' << overdraftLimit;
    }
    std::ostream& MoneyMarket::serialize(std::ostream& out) const
    {
        return out << '|' << monthlyInterestRate << '|' << minimumForInterest;
    }

    bool Savings::monthlyUpdate()
    {
        double interest{ balance * monthlyInterestRate };
        balance += interest;
        history.push_back(
            { Transaction::Interest, interest, "monthly interest" }
        );
        return true;
    }

    bool Checking::monthlyUpdate()
    {
        balance -= monthlyFee;
        history.push_back(
            { Transaction::Fee, monthlyFee, "monthly maintenance fee" }
        );
        return true;
    }

    bool MoneyMarket::monthlyUpdate()
    {
        if (balance < minimumForInterest) 
            return false;
        double interest{ balance * monthlyInterestRate };
        balance += interest;
        history.push_back(
            { Transaction::Interest, interest, "monthly interest" }
        );
        return true;
    }


    std::unique_ptr<Base> deserialize(const std::string& str)
    {
        std::stringstream ss(str);
        std::string tag, typeStr, idStr, owner, balStr;
        std::getline(ss, tag, '|');
        std::getline(ss, typeStr, '|');
        std::getline(ss, idStr, '|');
        std::getline(ss, owner, '|');
        std::getline(ss, balStr, '|');

        Type type{ deserializeType(typeStr) };
        int savedID{ std::stoi(idStr) };
        double bal{ std::stod(balStr) };

        switch (type)
        {
        case Type::Savings:
            {
                std::string rate;
                std::getline(ss, rate, '|');
                return std::make_unique<Savings>(
                    owner, bal, std::stod(rate), savedID
                );
            }
        case Type::Checking:
            {
                std::string limit;
                std::getline(ss, limit, '|');
                return std::make_unique<Checking>(
                    owner, bal, std::stod(limit), savedID
                );
            }
        case Type::MoneyMarket:
            {
                std::string rate, minBal;
                std::getline(ss, rate, '|'); 
                std::getline(ss, minBal, '|');
                return std::make_unique<MoneyMarket>(
                    owner, bal, std::stod(rate), std::stod(minBal), savedID
                );
            }
        default:
            throw Exception::FileIO(
                "Unrecognized account type in file: " + typeStr
            );
        }
    }
}