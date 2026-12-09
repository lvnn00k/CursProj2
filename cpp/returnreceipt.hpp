#pragma once

#include "returnreceipt.hpp"
#include "basereceipt.hpp"
#include "iprintable.hpp"
#include <iostream>
#include <memory>

namespace receipt 
{

class ReturnReceipt final : public BaseReceipt, public shift::IPrintable   
{
private:
    double m_sum;

public:
    ReturnReceipt(double sum);

    double GetSum() const override
    {
        return m_sum;
    }

    std::string TypeName() const override 
    {
        return "ReceiptReturn";
    }

    void Print(std::ostream& out) const override;
};

class SumLessThanZero : public std::runtime_error
{
public:
    explicit SumLessThanZero(double sum)
        : std::runtime_error{ "Введенная сумма не положительна: "
                                + std::to_string(sum) + "\n"}
    {}
};

}