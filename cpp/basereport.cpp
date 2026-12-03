#include "basereport.hpp"

namespace shift 
{

std::string BaseReport::Show(std::unique_ptr<std::unique_ptr<receipt::BaseReceipt>[]>& allReceipts, int array_size) const
{
    std::string text = GetName();
    int receiptCount = 0;
    int returnReceiptCount = 0;
    double receiptsSum = 0;
    double returnReceiptsSum = 0;
    for (int i = 0; i < array_size; i++) 
    {
        auto& item = allReceipts[i];
        if (item->GetTypeID())
        {
            receiptCount++;
            receiptsSum += item->GetSum();
        } 
        else
        {
            returnReceiptCount++;
            returnReceiptsSum += item->GetSum();
        } 
    }

    text += "Приход в кассу:\t" + std::to_string(receiptsSum) + "\n";
    text += "Чеков: " + std::to_string(receiptCount) +"\n";
    text += "Возраты:\t" + std::to_string(returnReceiptsSum) +"\n";
    text += "Чеков: " + std::to_string(returnReceiptCount) +"\n";
    text += "ИТОГ:\t" + std::to_string(receiptsSum-returnReceiptsSum) + "\n";
    return text;
}

void BaseReport::Print(std::string text) const
{
    std::cout << text;
}




}