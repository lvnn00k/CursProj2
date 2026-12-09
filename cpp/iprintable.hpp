#pragma once

#include "iprintable.hpp"
#include <string>

namespace shift
{
class IPrintable
{
public:
    virtual void Print(std::string text) const = 0;
    virtual bool IsPrintable() const = 0;
};

}