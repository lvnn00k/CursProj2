#include "shift.hpp"

namespace shift 
{
Shift::~Shift() 
{
    Z_Report z_report;
    z_report.MakeText();
    std::cout << z_report;
    X_Report x_report;
    x_report.ResetCount();
    std::cout << "\nСмена закрыта" << std::endl;
}

void Shift::PrintXReport()
{
    std::unique_ptr<X_Report> x_report = std::make_unique<X_Report>();
    x_report->MakeText();
    std::cout << *x_report;
    Registry<IPrintable>::Add(std::move(x_report));
}

void Shift::CreateNewReceipt() 
{
    int input;
    std::cout << "1. Чек прихода\n2. Чек возврата\n3. Вернуться назад\nВведите тип создаваемого чека: ";
    std::cin >> input;
    switch(input) 
    {
        case 1:
            HandleNewReceipt();
            break;
        case 2: 
            HandleNewReturnReceipt();
            break;
        default:
            return;
    }    
}

void Shift::HandleNewReceipt() 
{
    std::unique_ptr<receipt::Receipt> newReceipt = std::make_unique<receipt::Receipt>();
    NewReceiptActions(newReceipt);
    std::cout << *newReceipt;
    Registry<IPrintable>::Add(std::move(newReceipt));
}

void Shift::NewReceiptActions(std::unique_ptr<receipt::Receipt>& receipt) 
{
    int input;
    ReceiptAction receiptAction;
    do {
        std::cout << "1. Добавить позицию чека\n";
        std::cout << "2. Удалить позицию чека\n"; 
        std::cout << "3. Напечатать чек\n";
        std::cout << "Выберите пункт: ";
        std::cin >> input;
        receiptAction = static_cast<ReceiptAction>(input);
        switch (receiptAction) {
        case AddItem:
            receipt->AddNewItem();
            break;
        case DeleteItem:
            receipt->DeleteItem();
            break;
        case Back:
            std::cout << "\n";
            break;
        }
    } while (receiptAction != Back);

}

void Shift::HandleNewReturnReceipt()
{
    double returnSum;
    while (1) 
    {
        std::cout << "Введите сумму возврата: ";
        std::cin >> returnSum;
        try 
        {
            std::unique_ptr<receipt::ReturnReceipt> newReturnReceipt = std::make_unique<receipt::ReturnReceipt>(returnSum);
            std::cout << *newReturnReceipt;
            Registry<IPrintable>::Add(std::move(newReturnReceipt));
            break;
        }
        catch (const receipt::SumLessThanZero& error)
        {
            std::cout << error.what();
        }
        catch (const std::exception& error)
        {
            std::cout << "ошибка: " << error.what() << "\n";
        }
    }
}



}