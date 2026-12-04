#ifndef WORDTRIE_H
#define WORDTRIE_H

#include <cassert>
#include <memory>
#include <string_view>

namespace WordTrieHelpers
{
    inline int asciiToIndex(char);
}

template <int N = '~' - '!' + 1>
class WordTrie
{
public:
    WordTrie() = default;

    bool find(std::string_view sv) const
    {
        const Node* traverser{ &m_root };
        for (const char c : sv)
        {
            int index{ WordTrieHelpers::asciiToIndex(c) };
            if (!traverser->links[index])
                return false;
            traverser = traverser->links[index].get();
        }
        return traverser->endsWord;
    }

    void insert(std::string_view sv)
    {
        Node* traverser{ &m_root };
        for (const char c : sv)
        {
            int index{ WordTrieHelpers::asciiToIndex(c) };
            if (!traverser->links[index])
                traverser->links[index] = std::make_unique<Node>();
            traverser = traverser->links[index].get();
        }
        traverser->endsWord = true;
    }

private:
    struct Node
    {
        using LinkArr = std::unique_ptr<std::unique_ptr<Node>[]>;

        bool endsWord{ };
        LinkArr links{ std::make_unique<std::unique_ptr<Node>[]>(N) };
    };

    Node m_root{ };
};

namespace WordTrieHelpers
{
    int asciiToIndex(char c)
    {
        assert(c >= '!' && c <= '~');
        return c - '!';
    }
}

#endif