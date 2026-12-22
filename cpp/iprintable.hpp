#pragma once

#include "iprintable.hpp"
#include <string>

namespace shift
{
class IPrintable
{
public:
    virtual ~IPrintable() = default;
    virtual void Print(std::ostream& out) const = 0;
    virtual std::string TypeName() const = 0;
};

inline std::ostream& operator<<(std::ostream& out, IPrintable& item) {
    item.Print(out);     
    return out;
}

}