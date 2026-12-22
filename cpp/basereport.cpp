#include "basereport.hpp"

namespace shift 
{

void BaseReport::Print(std::ostream& out) const
{
    out << m_text;
}

void BaseReport::MakeText()
{
    std::string text = GetName();
    int receiptCount = 0;
    int returnReceiptCount = 0;
    double receiptsSum = 0;
    double returnReceiptsSum = 0;
    auto& array = Registry<IPrintable>::GetArray();

    auto isReceipt = [](const std::unique_ptr<IPrintable>& item) { return item->TypeName() == "Receipt"; };
    auto isReturnReceipt = [](const std::unique_ptr<IPrintable>& item) { return item->TypeName() == "ReceiptReturn"; };

    auto receiptsList = array | std::views::filter(isReceipt);
    auto returnReceiptsList = array | std::views::filter(isReturnReceipt);

    for (auto& item : receiptsList) 
    {
        auto* r = dynamic_cast<receipt::Receipt*>(item.get());
        receiptCount++;
        receiptsSum += r->GetSum();
    }
    text += "Приход в кассу:\t" + std::to_string(receiptsSum) + "\n";
    text += "Чеков: " + std::to_string(receiptCount) +"\n";

    for (auto& item : returnReceiptsList) 
    {
        auto* r = dynamic_cast<receipt::ReturnReceipt*>(item.get());
        returnReceiptCount++;
        returnReceiptsSum += r->GetSum();
    }
    text += "Возраты:\t" + std::to_string(returnReceiptsSum) +"\n";
    text += "Чеков: " + std::to_string(returnReceiptCount) +"\n";
    text += "ИТОГ:\t" + std::to_string(receiptsSum-returnReceiptsSum) + "\n";

    m_text = std::move(text);
    
}

}