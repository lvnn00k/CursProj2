#include "receipt.hpp"

namespace receipt 
{

double Receipt::GetSum() const
{
    double sum = 0;
    for (int i = 0; i < m_arraySize; i++)
    {
        sum += m_items[i].GetSum();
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
    int nds = 0, count;
    double price;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string name;
    while (1) 
    {
        std::cout << "Название: ";
        std::getline(std::cin, name);
        if (name.size() > 0) 
        {
            break;
        }
        std::cout << "Название товара не может быть пустой строкой.\n";
    }
    while (1) 
    {
        std::cout << "Цена: ";
        std::cin >> price;
        if (price >= 0) 
        {
            break;
        }
        std::cout << "Цена не может быть меньше 0.\n";
    } 
    while (1) 
    {
        std::cout << "Количество: ";
        std::cin >> count;
        if (count > 0) 
        {
            break;
        }
        std::cout << "Количесвто не может быть меньше 1.\n";
    } 

    AppendElementToItemsArray(name, price, nds, count);
}

void Receipt::ProductFromArray() 
{
    int number, count;
    while (1) 
    {
        std::cout << "Укажите номер товара: ";
        std::cin >> number;
        if (!(number < 0 or number > 3)) 
        {
            break;
        }
        std::cout << "Такого товара не существует.\n";
    }
    while (1) 
    {
        std::cout << "Количество: ";
        std::cin >> count;
        if (count > 0) 
        {
            break;
        }
        std::cout << "Количесвто не может быть меньше 1.\n";
    } 
    
    AppendElementToItemsArray(number-1, count);
}

Receipt& Receipt::operator+=(std::unique_ptr<ReceiptItem> newItem)
{
    m_arraySize ++;

    std::unique_ptr<ReceiptItem[]> newItems = std::make_unique<ReceiptItem[]>(m_arraySize);

    for (int i = 0; i < m_arraySize-1; i++)
    {
        newItems[i] = std::move(m_items[i]);
    } 

    newItems[m_arraySize-1] = std::move(*newItem);
    m_items = std::move(newItems);

    return *this;
}

void Receipt::AppendElementToItemsArray(std::string name, double price, int nds, int count) 
{
    auto product = std::make_shared<Product>(name, price, nds);
    auto newItem = std::make_unique<ReceiptItem>(std::move(product), count);
    (*this) += std::move(newItem);
}

void Receipt::AppendElementToItemsArray(int productId, int count) 
{
    auto product = WeakAtProduct(productId);
    auto newItem = std::make_unique<ReceiptItem>(product, count);
    (*this) += std::move(newItem);
}

std::shared_ptr<Product> Receipt::WeakAtProduct(int i) 
{
    auto owner = Products::instance();
    std::shared_ptr<Product> product(owner, &owner.get()[i]);
    return product;
}

void Receipt::DeleteItem() 
{
    if (IsReceiptEmpty()) 
    {
        return;
    }

    int number;
    while (1) 
    {
        std::cout << "Введите номер который хотите удалить: ";
        std::cin >> number;
        if (!(number < 0 or number > m_arraySize)) 
        {
            break; 
        }
        std::cout << "Позиции с таким номером нет.\n";
    }
    
    RemoveElementFromItemsArray(number-1);

}

void Receipt::RemoveElementFromItemsArray(int index)
{
    
    for (int i = index; i < m_arraySize-1; i++)
    {
        m_items[i] = std::move(m_items[i+1]);
    } 

    m_arraySize --;
    std::unique_ptr<ReceiptItem[]> newItems = std::make_unique<ReceiptItem[]>(m_arraySize);

    for (int i = 0; i < m_arraySize; i++) 
    {
        newItems[i] = std::move(m_items[i]);
    }
    
    m_items = std::move(newItems);

}

void Receipt::Show(std::ostream& out)
{
    std::string text = "";
    if (IsReceiptEmpty())
    {
        out << text;
        return;
    }

    for (int i = 0; i < m_arraySize; i++) 
    {
        auto* item = &m_items[i];
        text += std::string(item->GetName()) + "\t" + std::to_string(item->GetPrice()) + "*" + std::to_string(item->GetAmount()) + "\t=" + std::to_string(item->GetSum()) +"\n";
        text += "НДС " +  std::to_string(item->GetNDS()) + "%\n";
    }
    out << text;
}

void Receipt::Print(std::string text) const
{
    if (IsPrintable()) {
        std::cout << text << "\n";
        std::cout << "ИТОГО:\t\t" << std::to_string(GetSum()) <<"\n";
        return;
    }
    std::cout << "Невозможно напечатать чек" <<"\n";
    
}

bool Receipt::IsReceiptEmpty()
{
    if (m_arraySize == 0) 
    { 
        std::cout << "Чек пуст" << std::endl;
        m_printable = false;
        return true;
    }
    m_printable = true;
    return false;
}

}