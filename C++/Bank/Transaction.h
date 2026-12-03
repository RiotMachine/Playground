#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

namespace Transaction
{
    enum Type
    {
        Deposit,
        Withdrawal,
        TransferIn,
        TransferOut,
        Fee,
        Interest,
        max_types,
    };
    inline std::ostream& operator<<(std::ostream& out, const Type t)
    {
        switch (t)
        {
        case Deposit:     return out << "deposit";
        case Withdrawal:  return out << "withdrawal";
        case TransferIn:  return out << "transfer in";
        case TransferOut: return out << "transfer out";
        case Fee:         return out << "fee";
        case Interest:    return out << "interest";
        default:          return out << "???";
        }
    }
    inline Type deserializeType(std::string_view str)
    {
        if (str == "deposit")      return Deposit;
        if (str == "withdrawal")   return Withdrawal;
        if (str == "transfer in")  return TransferIn;
        if (str == "transfer out") return TransferOut;
        if (str == "fee")          return Fee;
        if (str == "interest")     return Interest;
        return max_types;
    }

    struct Record
    {
        Type        type;
        double      amount;
        std::string memo;
    };
    inline std::ostream& operator<<(std::ostream& out, const Record& r)
    {
        return out << "TX|" << r.type << '|' << r.amount << '|' << r.memo;
    }
    inline Record deserializeRecord(const std::string& str)
    {
        std::stringstream ss(str);
        std::string tag, typeStr, amtStr, memo;
        std::getline(ss, tag, '|');
        std::getline(ss, typeStr, '|');
        std::getline(ss, amtStr, '|');
        std::getline(ss, memo);
        return { deserializeType(typeStr), std::stod(amtStr), memo };
    }
}

#endif