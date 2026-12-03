#pragma once

#include "basereport.hpp"

#include "receipt.hpp"
#include "iprintable.hpp"
#include <iostream>
#include <memory>

namespace shift
{
class BaseReport : public IPrintable 
{
   
public:
    BaseReport() = default;
    std::string Show(std::unique_ptr<std::unique_ptr<receipt::BaseReceipt>[]>& allReceipts, int array_size) const;
    void Print(std::string text) const override;
    bool IsPrintable() const override 
    {
        return true;
    }

protected:
    virtual std::string GetName() const = 0;
};
}