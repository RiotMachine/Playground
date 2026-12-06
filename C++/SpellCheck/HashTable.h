#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "LinkedList.h"
#include <memory>
#include <string>
#include <string_view>
#include <utility>

namespace Helpers
{
    static constexpr int s_maxHashBuckets{ 1'403'641 };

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
        m_table{ std::make_unique<Table>(m_buckets) } {}

    bool find(const T& value) const
    {
        int hashValue{ Helpers::hash(value, m_buckets) };
        return m_table[hashValue].find(value);
    }

    void insert(const T& value)
    {
        if (m_buckets < Helpers::s_maxHashBuckets && loadFactor() > s_maxLoad)
            grow();
        int hashValue{ Helpers::hash(value, m_buckets) };
        m_table[hashValue].insert(value);
        ++m_size;
    }

private:
    using Table = LinkedList<T>[];

    static constexpr double s_maxLoad{ 0.75 };
    int m_size{ };
    int m_buckets{ 5 };
    std::unique_ptr<Table> m_table{ };

    double loadFactor() const 
    {
        return static_cast<double>(m_size) / m_buckets;
    }

    void grow()
    {
        int newCapacity{ Helpers::nextPrimeDouble(m_buckets) };
        std::unique_ptr<Table> newTable{
            std::make_unique<Table>(newCapacity)
        };
        for (int i{ }; i < m_buckets; ++i)
        {
            for (const T& element : m_table[i])
            {
                int newHash{ Helpers::hash(element, newCapacity) };
                newTable[newHash].insert(element);
            }
        }
        m_table = std::move(newTable);
        m_buckets = newCapacity;
    }
};

namespace Helpers
{
    int nextPrimeDouble(int x)
    {
        static constexpr int primes[]{
            3, 7, 17, 37, 79, 163, 331, 673, 1361, 2729, 5471, 
            10949, 21911, 43853, 87719, 175447, 350899, 701819,
            s_maxHashBuckets
        };
        static constexpr int primesSize{
            sizeof(primes) / sizeof(primes[0])
        };

        if (x > s_maxHashBuckets / 2)
            return s_maxHashBuckets;

        x *= 2;
        // compiler complains unless I return something after the loop
        // so not iterating over max array val
        for (int i{ }; i < primesSize - 1; ++i)
        {
            if (x <= primes[i])
                return primes[i];
        }
        return s_maxHashBuckets;
    }

    int hash(std::string_view sv, int modulus)
    {
        int horner{ }; // using Horner's algorithm
        // modulus and powers of 31 have distributive property
        // doing it piecemeal avoids overflow
        for (const unsigned char c : sv)
        {
            int charHash{ (horner + c) * 31 };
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