#include "returnreceipt.hpp"

namespace receipt 
{

ReturnReceipt::ReturnReceipt(double sum)
{
    if (sum <= 0) 
    {
        throw SumLessThanZero{ sum };
    }
    m_sum = sum;
}

void ReturnReceipt::Print(std::string text) const
{
    std::cout << text;
}

void ReturnReceipt::Show(std::ostream& out) 
{
    out << "Возврат прихода:\n\t" << m_sum << "* 1 = " << m_sum << "\n" << "ИТОГО:\t\t" << m_sum << "\n";
}
}