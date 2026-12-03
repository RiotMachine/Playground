#ifndef ACCOUNT_H
#define ACCOUNT_H

#include "Transaction.h"
#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace Account
{
    enum class Type
    {
        Savings,
        Checking,
        MoneyMarket,
        max_types,
    };
    std::ostream& operator<<(std::ostream&, const Type);
    Type deserializeType(std::string_view);

    inline int              g_nextID{ 1000 };
    static constexpr double s_startingBalance{ 25.0 };

    struct Base
    {
    public:
        Base(Type t)
          : type{ t } {}
        Base(int id, const std::string& name, double bal, Type t)
          : ID{ id }, ownerName{ name }, balance{ bal }, type{ t }
        {
            if (g_nextID <= id)
                g_nextID = id + 1;
        }
        virtual ~Base() = default;

        int         ID{ g_nextID++ };
        std::string ownerName;
        double      balance{ s_startingBalance };
        std::vector<Transaction::Record> history;
        Type        type;

        virtual bool monthlyUpdate() = 0;
        virtual bool lacks(double amount) const { return balance < amount; }
        friend bool operator==(const Base&, const Base&);
        friend std::ostream& operator<<(std::ostream&, const Base&);

    private:
        virtual std::ostream& serialize(std::ostream&) const = 0;
    };


    struct Savings : public Base
    {
    public:
        Savings()
          : Base(Type::Savings) {}
        Savings(
            const std::string& name, double bal, 
            double rate=0.02, int id=g_nextID++
        )
          : Base(id, name, bal, Type::Savings), monthlyInterestRate{ rate } {}

        double monthlyInterestRate{ 0.02 };
        bool monthlyUpdate() override;

    private:
        std::ostream& serialize(std::ostream&) const override;
    };


    struct Checking : public Base
    {
    public:
        Checking()
          : Base(Type::Checking) {}
        Checking(
            const std::string& name, double bal, 
            double limit=100.0, int id=g_nextID++
        )
          : Base(id, name, bal, Type::Checking), overdraftLimit{ limit } {}

        double monthlyFee{ 5.0 };
        double overdraftLimit{ 100.0 };
        bool monthlyUpdate() override;
        bool lacks(double amount) const override
        {
            return balance + overdraftLimit < amount;
        }

    private:
        std::ostream& serialize(std::ostream&) const override;
    };


    struct MoneyMarket : public Base
    {
    public:
        MoneyMarket()
          : Base(Type::MoneyMarket) {}
        MoneyMarket(
            const std::string& name, double bal, 
            double rate=0.015, double min=2500.0, int id=g_nextID++
        )
          : Base(id, name, bal, Type::MoneyMarket), 
            monthlyInterestRate{ rate }, minimumForInterest{ min } {}

        double monthlyInterestRate{ 0.015 };
        double minimumForInterest{ 2500.0 };
        bool monthlyUpdate() override;

    private:
        std::ostream& serialize(std::ostream&) const override;
    };

    std::unique_ptr<Base> deserialize(const std::string&);
}

#endif