#ifndef EXCEPTION_H
#define EXCEPTION_H

#include <stdexcept>
#include <string>

namespace Exception
{
    class Base : public std::runtime_error {
    public:
        explicit Base(const std::string& msg) 
          : std::runtime_error(msg) {}
    };
    class InsufficientFunds : public Base {
    public:
        explicit InsufficientFunds(const std::string& msg) 
          : Base(msg) {}
    };
    class InvalidAmount : public Base {
    public:
        explicit InvalidAmount(const std::string& msg)
          : Base(msg) {}
    };
    class AccountNotFound : public Base {
    public:
        explicit AccountNotFound(const std::string& msg)
          : Base(msg) {}
    };
    class FileIO : public Base {
    public:
        explicit FileIO(const std::string& msg) 
          : Base(msg) {}
    };
    class BranchFull : public Base {
    public:
        explicit BranchFull(const std::string& msg) 
          : Base(msg) {}
    };
}

#endif