#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include <algorithm>
#include <cassert>
#include <initializer_list>
#include <memory>
#include <utility>

template <typename T>
class DynamicArray
{
public:
    DynamicArray(int capacity=2)
      : m_capacity{ capacity },
        m_data{ std::make_unique<T[]>(m_capacity) } {}
    DynamicArray(std::initializer_list<T> list)
      : DynamicArray(list.size())
    {
        std::copy(list.begin(), list.end(), m_data.get());
        m_size = list.size();
    }

    T& operator[](int index)
    {
        assert(index >= 0 && index < m_size);
        return m_data[index];
    }
    const T& operator[](int index) const
    {
        assert(index >= 0 && index < m_size);
        return m_data[index];
    }

    int size() const { return m_size; }

    void pushBack(const T& item)
    {
        if (m_size == m_capacity)
            grow();
        m_data[m_size++] = item;
    }

private:
    int m_size{ };
    int m_capacity{ 2 };
    std::unique_ptr<T[]> m_data{ };

    void grow()
    {
        int largerCapacity{ std::max(m_capacity, 1) * 2 };
        std::unique_ptr<T[]> largerArr{
            std::make_unique<T[]>(largerCapacity)
        };
        std::copy_n(m_data.get(), m_size, largerArr.get());
        m_data = std::move(largerArr);
        m_capacity = largerCapacity;
    }
};

#endif