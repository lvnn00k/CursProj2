#pragma once

#include "product.hpp"

#include <vector>
#include <string>
#include <iostream>
#include <memory>

namespace receipt 
{

class Product 
{
private:
    std::string m_name;
    double m_price;
    int m_nds;

public:
    Product(std::string name, double price, int nds);
    Product() = default;
    ~Product() = default;

    [[nodiscard]] std::string GetName() const
    {
        return m_name;
    }

    [[nodiscard]] double GetPrice() const
    {
        return m_price;
    }

    [[nodiscard]] int GetNDS() const
    {
        return m_nds;
    }

};

class Products
{
public:
    static std::vector<std::shared_ptr<Product>>& instance() {
        static std::vector<std::shared_ptr<Product>> products = [] {
            std::vector<std::shared_ptr<Product>> v;
            v.push_back(std::make_shared<Product>("one", 100.00, 22));
            v.push_back(std::make_shared<Product>("two", 200.00, 0));
            v.push_back(std::make_shared<Product>("three", 300.00, 22));
            return v;
        }();
        
        return products;
    }
    Products() = delete;
};

}