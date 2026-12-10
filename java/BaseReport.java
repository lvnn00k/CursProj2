package shift;

import java.util.ArrayList;
import java.util.List;
import java.util.function.Predicate;
import receipt.*;

public abstract class BaseReport implements Printable {
    protected  String reportText;
    @Override
    public String typeName()
    {
        return "Report";
    }
    @Override
    public void print()
    {
        System.out.print(reportText);
    }
    
    public void makeText()
    {
        String text = getName();
        var array = Registry.getArray();
        int receiptCount = 0;
        int returnReceiptCount = 0;
        double receiptsSum = 0;
        double returnReceiptsSum = 0; 
        Predicate<Printable> isReceipt = item -> item.typeName().equals("Receipt");
        Predicate<Printable> isReturnReceipt = item -> item.typeName().equals("ReceiptReturn");

        List<Printable> receiptsList = array.stream()
                .filter(isReceipt)
                .toList();

        List<Printable> returnReceiptsList = array.stream()
                .filter(isReturnReceipt)
                .toList();
        for (var receipt : receiptsList) 
        {
            if (receipt instanceof Receipt r) {
                receiptCount++;
                receiptsSum += r.getSum();
            }
            
        }
        text += "Приход в кассу:\t" + receiptsSum + "\n";
        text += "Чеков: " + receiptCount + "\n";

        for (var receipt : returnReceiptsList)
        {
            if (receipt instanceof ReturnReceipt r) {
                returnReceiptCount++;
                returnReceiptsSum += r.getSum();
            }
            
        }
        text += "Возраты:\t" + returnReceiptsSum + "\n";
        text += "Чеков: " + returnReceiptCount + "\n";
        text += "ИТОГ:\t" + (receiptsSum-returnReceiptsSum) + "\n";
        reportText = text;
    }

    protected abstract String getName();
}