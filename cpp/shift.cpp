#include "shift.hpp"

namespace shift 
{
Shift::~Shift() 
{
    Z_Report z_report;
    std::string text = z_report.Show(m_receipts, m_arraySize);
    z_report.Print(text);
    X_Report x_report;
    x_report.ResetCount();
    std::cout << "\nСмена закрыта" << std::endl;
}

void Shift::PrintXReport()
{
    std::unique_ptr<X_Report> report = std::make_unique<X_Report>();
    int input;
    std::string text = report->Show(m_receipts, m_arraySize);
    std::cout << "Печатать отчет? 1/0: ";
    std::cin >> input;
    if (input) 
    {
        report->Print(text);
        std::unique_ptr<Registry<X_Report>> registry = std::make_unique<Registry<X_Report>>();
        registry->Add(std::move(report));
    }
}

void Shift::CreateNewReceipt() 
{
    int input;
    std::string text = "";
    std::cout << "1. Чек прихода\n2. Чек возврата\n3. Вернуться назад\nВведите тип создаваемого чека: ";
    std::cin >> input;
    std::unique_ptr<receipt::BaseReceipt> newReceipt;
    switch(input) 
    {
        case 1:
            newReceipt = std::make_unique<receipt::Receipt>();
            NewReceiptActions(newReceipt);
            break;
        case 2: 
            double returnSum;
            while (1) 
            {
                std::cout << "Введите сумму возврата: ";
                std::cin >> returnSum;
                try 
                {
                    newReceipt = std::make_unique<receipt::ReturnReceipt>(returnSum);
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
            
            break;
        default:
            return;
    }
    std::cout << *newReceipt;
    AppendReceiptToShift(std::move(newReceipt));
}

void Shift::NewReceiptActions(std::unique_ptr<receipt::BaseReceipt>& receipt) 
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

void Shift::AppendReceiptToShift(std::unique_ptr<receipt::BaseReceipt> newReceipt) 
{
    m_arraySize ++;

    std::unique_ptr<std::unique_ptr<receipt::BaseReceipt>[]> tempArray = std::make_unique<std::unique_ptr<receipt::BaseReceipt>[]>(m_arraySize);

    for (int i = 0; i < m_arraySize-1; i++)
    {
        tempArray[i] = std::move(m_receipts[i]);
    } 
    
    tempArray[m_arraySize-1] = std::move(newReceipt);
    m_receipts = std::move(tempArray);
    std::unique_ptr<Registry<receipt::BaseReceipt>> registry = std::make_unique<Registry<receipt::BaseReceipt>>();
    registry->Add(std::move(newReceipt));
}

}