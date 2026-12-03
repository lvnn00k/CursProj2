#pragma once

#include "basereceipt.hpp"
#include "iprintable.hpp"
#include <iostream>

namespace receipt 
{

class BaseReceipt : public shift::IPrintable  
{
public:
    BaseReceipt() = default;
    virtual ~BaseReceipt() = default;
    virtual void Show(std::ostream& out) = 0;
    virtual double GetSum() const = 0;
    virtual int GetTypeID() const = 0;
    virtual void AddNewItem() {};
    virtual void DeleteItem() {};
};

std::ostream& operator<<(std::ostream& out, BaseReceipt& receipt);
}
