#pragma once

#include "registry.hpp"


#include "receipt.hpp"
#include "returnreceipt.hpp"
#include "basereport.hpp"
#include "iprintable.hpp"
#include <string>
#include <algorithm>
#include <iostream>
#include <memory>

namespace shift
{
template <typename T>
    requires std::derived_from<T, IPrintable>
class Registry 
{
private:
    inline static std::vector<std::unique_ptr<T>> m_items;

public:
    Registry() = delete;
    static std::vector<std::unique_ptr<T>>& GetArray()
    {
        return m_items;
    }
    
    static void Add(std::unique_ptr<T> newItem)
    {
        m_items.push_back(std::move(newItem));

    }

    static void PrintAllData()
    {
        std::ranges::sort(m_items, [](const auto& a, const auto& b) {
            return a->TypeName() < b->TypeName();
        });
        for (auto& item : m_items)
        {
            std::cout << *item;
            std::cout << "\n--------------------------------------\n";
        }
    }
};

}