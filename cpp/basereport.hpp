#pragma once

#include "basereport.hpp"

#include "receipt.hpp"
#include "returnreceipt.hpp"
#include "iprintable.hpp"
#include "registry.hpp"
#include <ranges>
#include <iostream>
#include <memory>

namespace shift
{
class BaseReport : public IPrintable 
{ 
public:
    BaseReport() = default;
    void Print(std::ostream& out) const override;
    std::string TypeName() const override 
    {
        return "Report";
    }
    void MakeText();

protected:
    std::string m_text;
    virtual std::string GetName() const = 0;
    
};
}