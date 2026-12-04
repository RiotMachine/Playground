#ifndef SPELLFIX_H
#define SPELLFIX_H

#include "HashTable.h"
#include "LinkedList.h"
#include "WordTrie.h"
#include <cctype>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

namespace SpellFixHelpers
{
    inline std::string normalize(std::string_view);
}

class SpellFix
{
public:
    bool loadDictionary(const std::string& filename)
    {
        std::ifstream file{ filename };
        if (!file)
            return false;
        std::string word;
        while (std::getline(file, word))
        {
            word = SpellFixHelpers::normalize(word);
            m_spellcheck.insert(word);
            m_suggestions.insert(word);
        }
        return true;
    }

    bool checkText(const std::string& filename)
    {
        std::ifstream file{ filename };
        if (!file)
            return false;
        std::string token;
        while (file >> token)
        {
            token = SpellFixHelpers::normalize(token);
            if (!token.empty() && !m_spellcheck.find(token))
                m_misspeltWords.insert(token);
        }
        return true;
    }

    void displayMisspeltWords() const
    {
       for (const auto& word : m_misspeltWords)
           std::cout << word << '\n';
    }

private:
    HashTable<std::string>  m_spellcheck;
    LinkedList<std::string> m_misspeltWords;
    WordTrie<>              m_suggestions;
};

namespace SpellFixHelpers
{
    std::string normalize(std::string_view sv)
    {
        auto isAlnum =
            [](unsigned char c) -> bool
            { return std::isalnum(c); };
        
        while (
            !sv.empty() && !isAlnum(sv.front())
        )
            sv.remove_prefix(1);
        while (
            !sv.empty() && !isAlnum(sv.back())
        )
            sv.remove_suffix(1);

        std::string normalized{ };
        for (char c : sv)
        {
            normalized += static_cast<char>(
                std::tolower(static_cast<unsigned char>(c))
            );
        }
        return normalized;
    }
}

#endif