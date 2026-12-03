#include "receipt.hpp"

namespace receipt 
{

std::ostream& operator<<(std::ostream& out, BaseReceipt& receipt) {
    receipt.Show(out);     
    return out;
}

}