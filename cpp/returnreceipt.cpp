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

std::string ReturnReceipt::Show() 
{
    std::string text = "Возврат прихода:\n\t" + std::to_string(m_sum) + "* 1 = " + std::to_string(m_sum) + "\n";
    text += "ИТОГО:\t\t" + std::to_string(m_sum) + "\n";
    return text;
}
}