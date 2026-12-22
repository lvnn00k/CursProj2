#pragma once

#include "consoleinput.hpp"
#include <variant>
#include <string>
#include <iostream>
#include <functional>

namespace receipt 
{

class ConsoleInput 
{
public:
    using Field = std::variant<int, double, std::string>;

    template <typename T, typename Validator = std::nullptr_t>
    static T GetData(const std::string& param,
                           const std::string& err,
                           Validator validator = nullptr)
    {
        Field field = T{};
        std::function<bool(const Field&)> wrapped;
        if constexpr (!std::is_same_v<Validator, std::nullptr_t>) {
            wrapped = [validator](const Field& f) -> bool {
                if (auto* p = std::get_if<T>(&f))
                    return validator(*p); 
                return false;
            };
        }
        GetFromUser(field, param, err, wrapped);
        return std::get<T>(field);
    }

    ConsoleInput() = delete;
private:
    template <typename... Handlers>
    struct Overloaded : Handlers...
    {
        using Handlers::operator()...;
    };
    static void GetFromUser(Field& field,
                            const std::string& param,
                            const std::string& err,
                            std::function<bool(const Field&)> validator = nullptr)
    {
        while (1) 
        {
            std::cout << param <<": ";
            bool ok = std::visit(Overloaded{
                [&](int& number) -> bool { 
                    std::cin >> number;
                    return validator(field); 
                },
                [&](double& number) -> bool { 
                    std::cin >> number;
                    return validator(field);
                },
                [&](std::string& s) -> bool { 
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::getline(std::cin, s);
                    return !s.empty();
                }
            }, field);
            if (ok) break;
            std::cout << err <<"\n";
        }
    }
};
}
