#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iterator>
#include <memory>
#include <utility>

template <typename T>
class LinkedList
{
public:
    struct Iterator;
    struct ConstIterator;

    LinkedList() = default;

    Iterator begin() { return Iterator { m_head.get() }; }
    Iterator end()   { return Iterator { nullptr }; }
    ConstIterator begin() const { return ConstIterator { m_head.get() }; }
    ConstIterator end() const   { return ConstIterator { nullptr }; }

    bool find(const T& value) const
    {
        ConstIterator it{ begin() };
        while (it != end())
        {
            if (*it == value)
                return true;
            ++it;
        }
        return false;
    }

    void insert(const T& value)
    {
        m_head = std::make_unique<Node>(
            Node { value, std::move(m_head) }
        );
    }

    void remove(const T& value)
    {
        Node* previous{ };
        Iterator it{ begin() };
        while (it != end())
        {
            if (*it == value)
            {
                if (previous)
                    previous->next = std::move(it.m_ptr->next);
                else
                    m_head = std::move(m_head->next);
                break;
            }
            previous = it.m_ptr;
            ++it;
        }
    }

private:
    struct Node
    {
        T data{ };
        std::unique_ptr<Node> next{ };
    };

    std::unique_ptr<Node> m_head{ };
};


template <typename T>
struct LinkedList<T>::Iterator
{
public:
    friend void LinkedList::remove(const T&);

    using iterator_category = std::forward_iterator_tag;
    using difference_type   = std::ptrdiff_t;
    using value_type        = T;
    using pointer           = T*;
    using reference         = T&;

    explicit Iterator(Node* ptr)
      : m_ptr(ptr) {}

    reference operator*() const { return m_ptr->data; }
    pointer operator->()  const { return &(m_ptr->data); }
    Iterator& operator++() {
        m_ptr = m_ptr->next.get();
        return *this;
    }
    Iterator operator++(int) {
        Iterator tmp{ *this };
        ++(*this);
        return tmp;
    }
    friend bool operator==(const Iterator& a, const Iterator& b) {
        return a.m_ptr == b.m_ptr; 
    }
    friend bool operator!=(const Iterator& a, const Iterator& b) {
        return a.m_ptr != b.m_ptr;
    }

private:
    Node* m_ptr;
};
template <typename T>
struct LinkedList<T>::ConstIterator
{
public:
    friend void LinkedList::remove(const T&);

    using iterator_category = std::forward_iterator_tag;
    using difference_type   = std::ptrdiff_t;
    using value_type        = T;
    using pointer           = const T*;
    using reference         = const T&;

    explicit ConstIterator(Node* ptr)
      : m_ptr(ptr) {}

    reference operator*() const { return m_ptr->data; }
    pointer operator->()  const { return &(m_ptr->data); }
    ConstIterator& operator++() {
        m_ptr = m_ptr->next.get();
        return *this;
    }
    ConstIterator operator++(int) {
        ConstIterator tmp{ *this };
        ++(*this);
        return tmp;
    }
    friend bool operator==(const ConstIterator& a, const ConstIterator& b) {
        return a.m_ptr == b.m_ptr; 
    }
    friend bool operator!=(const ConstIterator& a, const ConstIterator& b) {
        return a.m_ptr != b.m_ptr;
    }

private:
    Node* m_ptr;
};

#endif