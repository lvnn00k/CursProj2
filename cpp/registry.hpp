#pragma once

#include "registry.hpp"


#include "receipt.hpp"
#include "returnreceipt.hpp"
#include "basereport.hpp"
#include "iprintable.hpp"
#include <string>
#include <iostream>
#include <memory>

namespace shift
{
template <typename T>
    requires std::derived_from<T, IPrintable>
class Registry 
{
private:
    int m_arraySize = 0;
    std::unique_ptr<std::unique_ptr<T>[]> m_items = std::make_unique<std::unique_ptr<T>[]>(m_arraySize);

public:
    Registry() = default;
    void Add(std::unique_ptr<T> newItem)
    {
        m_arraySize ++;

        std::unique_ptr<std::unique_ptr<T>[]> newItems = std::make_unique<std::unique_ptr<T>[]>(m_arraySize);

        for (int i = 0; i < m_arraySize-1; i++)
        {
            newItems[i] = std::move(m_items[i]);
        } 

        newItems[m_arraySize-1] = std::move(newItem);
        m_items = std::move(newItems);

    }
    T GetByID(int id)
    {
        if (id >= m_arraySize || id < 0)
        {
            return nullptr;
        }
        return *m_items[id];
    }
};
}