#pragma once

#include "basereceipt.hpp"

namespace receipt 
{

class BaseReceipt 
{
public:
    BaseReceipt() = default;
    virtual ~BaseReceipt() = default;
    virtual double GetSum() const = 0;
    virtual void AddNewItem() {};
    virtual void DeleteItem() {};
};

}
