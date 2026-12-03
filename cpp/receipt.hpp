#pragma once

#include "receipt.hpp"
#include "basereceipt.hpp"

#include "receiptitem.hpp"
#include <iostream>
#include <memory>
#include <limits>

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
    void AppendElementToItemsArray(std::string name, double price, int nds, int count);
    void NewProduct();
    void ProductFromArray();
    [[nodiscard]] bool IsReceiptEmpty();
    [[nodiscard]] std::shared_ptr<Product> WeakAtProduct(int i);

public:
    Receipt() = default;
    void AddNewItem() override;
    void DeleteItem()override;
    void Show(std::ostream& out) override;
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

    Receipt& operator+=(std::unique_ptr<ReceiptItem> newItem);
    friend std::ostream& operator<<(std::ostream& out, Receipt receipt);

}; 
}