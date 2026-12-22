#include "receipt.hpp"

namespace receipt 
{

double Receipt::GetSum() const
{
    double sum = 0;
    for (auto& item : m_items)
    {
        sum += item->GetSum();
    } 

    return sum;
}

void Receipt::AddNewItem()
{   
    int input, cont = 1;
    while (cont) 
    {
        cont = 0;
        std::cout << "1. Существующий товар\n";
        std::cout << "2. Ввести товар вручную\n"; 
        std::cout << "Выберите пункт: ";
        std::cin >> input;
        switch (input) {
        case 1:
            ProductFromArray();
            break;
        case 2:
            NewProduct();
            break;
        default:
            cont = 1; 
            break;
        }
    }
}

void Receipt::NewProduct()
{
    int nds = 0;
    std::string name = ConsoleInput::GetData<std::string>("Название", "Название товара не может быть пустой строкой.");
    double price = ConsoleInput::GetData<double>("Цена", "Цена не может быть меньше 0.", [](double x) { return x >= 0; });
    int count = ConsoleInput::GetData<int>("Количество", "Количесвто не может быть меньше 1.", [](int x) { return x > 0; });
    auto product = std::make_shared<Product>(name, price, nds);
    auto newItem = std::make_unique<ReceiptItem>(std::move(product), count);
    m_items.push_back(std::move(newItem));
}

void Receipt::ProductFromArray() 
{
    auto products = Products::instance();
    int i = 1;
    std::cout << "Список товаров:\n";
    for (auto& item : products)
    {
        std::cout << "  " << i++ << ") " << item->GetName() << "\t" << item->GetPrice() << "\n";
    }
    int number = ConsoleInput::GetData<int>("Укажите номер товара", "Такого товара не существует.", [products](int x) { return x > 0 and x <= products.size()+1; });
    int count = ConsoleInput::GetData<int>("Количество", "Количесвто не может быть меньше 1.", [](int x) { return x > 0; }); 
    std::shared_ptr<Product> product = products[number - 1];
    auto newItem = std::make_unique<ReceiptItem>(product, count);
    m_items.push_back(std::move(newItem));
}

void Receipt::DeleteItem() 
{
    if (IsReceiptEmpty()) 
    {
        return;
    }

    int number = ConsoleInput::GetData<int>("Введите номер который хотите удалить", "Позиции с таким номером нет.", [this](int x) {return x > 0 and x < m_items.size(); } );
    
    auto item = m_items.begin() + number - 1;
    m_items.erase(item);

}

void Receipt::Print(std::ostream& out) const
{
    if (IsReceiptEmpty())
    {
        out << "Невозможно напечатать.";
        return;
    }

    std::string text = "";
    for (auto& item : m_items) 
    {
        text += std::string(item->GetName()) + "\t" + std::to_string(item->GetPrice()) + "*" + std::to_string(item->GetAmount()) + "\t=" + std::to_string(item->GetSum()) +"\n";
        text += "НДС " +  std::to_string(item->GetNDS()) + "%\n";
    }
    text += "ИТОГО:\t\t" + std::to_string(GetSum()) + "\n";
    out << text;
}

bool Receipt::IsReceiptEmpty() const
{
    if (m_items.empty()) 
    { 
        std::cout << "Чек пуст" << std::endl;
        return true;
    }
    return false;
}

}