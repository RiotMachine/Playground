#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "LinkedList.h"
#include <limits>
#include <memory>
#include <string>
#include <string_view>
#include <utility>

namespace HashHelpers
{
    inline int nextPrimeDouble(int);
    inline int hash(std::string_view, int modulus);
    inline int hash(char, int modulus);
}

template <typename T>
class HashTable
{
public:
    HashTable(int buckets=5)
      : m_buckets{ buckets },
        m_table{ std::make_unique<LinkedList<T>[]>(m_buckets) } {}

    bool find(const T& value) const
    {
        int hashValue{ HashHelpers::hash(value, m_buckets) };
        return m_table[hashValue].find(value);
    }

    void insert(const T& value)
    {
        if (loadFactor() > s_maxLoad)
            grow();
        int hashValue{ HashHelpers::hash(value, m_buckets) };
        m_table[hashValue].insert(value);
        ++m_size;
    }

private:
    using Table = std::unique_ptr<LinkedList<T>[]>;

    static constexpr double s_maxLoad{ 0.75 };
    int m_size{ };
    int m_buckets{ 5 };
    Table m_table{ };

    double loadFactor() const 
    {
        return static_cast<double>(m_size) / m_buckets;
    }

    void grow()
    {
        int newCapacity{ HashHelpers::nextPrimeDouble(m_buckets) };
        Table newTable{
            std::make_unique<LinkedList<T>[]>(newCapacity)
        };
        for (int i{ }; i < m_buckets; ++i)
        {
            for (const T& element : m_table[i])
            {
                int newHash{ HashHelpers::hash(element, newCapacity) };
                newTable[newHash].insert(element);
            }
        }
        m_table = std::move(newTable);
        m_buckets = newCapacity;
    }
};

namespace HashHelpers
{
    int nextPrimeDouble(int x)
    {
        if (x >= (std::numeric_limits<int>::max() - 1) / 2)
            return std::numeric_limits<int>::max();
        int value{ x * 2 + 1 };
        static constexpr int primes[]{
            3, 7, 17, 37, 79, 163, 331, 673, 1361, 2729, 5471, 
            10949, 21911, 43853, 87719, 175447, 350899, 701819,
            1403641
        };
        int primesSize{ sizeof(primes) / sizeof(primes[0]) };
        for (int i{ }; i < primesSize; ++i)
        {
            if (value <= primes[i])
                return primes[i];
        }
        do
        {
            bool isPrime{ true };
            for (int i{ 3 }; i <= value / i; i += 2)
            {
                if (value % i == 0)
                {
                    isPrime = false;
                    break;
                }
            }
            if (isPrime)
                return value;
            if (value >= std::numeric_limits<int>::max() - 2)
                break;
        } while (value += 2);
        return std::numeric_limits<int>::max();
    }

    int hash(std::string_view sv, int modulus)
    {
        int horner{ }; // using Horner's algorithm
        // modulus and powers of 31 have distributive property
        // doing it piecemeal avoids overflow
        for (const char c : sv)
        {
            int charHash{ 
                (horner + static_cast<unsigned char>(c)) * 31
            };
            horner = charHash % modulus;
        }
        return horner;
    }
    int hash(char c, int modulus) 
    { 
        return hash(std::string { c }, modulus);
    }
}

#endif