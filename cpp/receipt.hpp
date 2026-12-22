#pragma once

#include "receipt.hpp"
#include "basereceipt.hpp"

#include "receiptitem.hpp"
#include "consoleinput.hpp"
#include "iprintable.hpp"
#include <iostream>
#include <memory>
#include <limits>

namespace receipt 
{

class Receipt : public BaseReceipt, public shift::IPrintable 
{
private:
    std::vector<std::unique_ptr<ReceiptItem>> m_items;
    void NewProduct();
    void ProductFromArray();
    [[nodiscard]] bool IsReceiptEmpty() const;

public:
    Receipt() = default;
    void AddNewItem() override;
    void DeleteItem() override;
    void Print(std::ostream& out) const override;
    double GetSum() const override; 

    std::string TypeName() const override 
    {
        return "Receipt";
    }

}; 
}