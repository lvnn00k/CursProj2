#pragma once

#include "returnreceipt.hpp"
#include "basereceipt.hpp"

#include <iostream>
#include <memory>

namespace receipt 
{

class ReturnReceipt final : public BaseReceipt  
{
private:
    double m_sum;

public:
    ReturnReceipt(double sum);
    void Print(std::string text) const override;

    double GetSum() const override
    {
        return m_sum;
    }

    int GetTypeID() const override
    {
        return 0;
    }

    bool IsPrintable() const override
    {
        return true;
    }

    void Show(std::ostream& out) override;
    friend std::ostream& operator<<(std::ostream& out, ReturnReceipt receipt);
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