#pragma once

#include "receipt.hpp"
#include "basereceipt.hpp"

#include "receiptitem.hpp"
#include <iostream>
#include <memory>

namespace receipt 
{
 
class Receipt : public BaseReceipt
{
private:
    bool m_printable = false;
    size_t m_arraySize = 0;
    std::unique_ptr<ReceiptItem[]> m_items = std::make_unique<ReceiptItem[]>(m_arraySize);
    void RemoveElementFromItemsArray(int index);
    void AppendElementToItemsArray(int productId, int count);
    [[nodiscard]] bool IsReceiptEmpty();
    [[nodiscard]] std::weak_ptr<Product> WeakAtProduct(int i);

public:
    Receipt() = default;
    void AddNewItem() override;
    void DeleteItem()override;
    std::string Show() override;
    void Print(std::string text) const override;
    double GetSum() const override; 
    int GetTypeID() const override
    {
        return 1;
    }

    bool IsPrintable() const override
    {
        return m_printable;
    }

    void Binding() {
        std::cout << "Basereceipt\n";
    }

}; 
}