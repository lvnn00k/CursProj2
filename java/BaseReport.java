package shift;

import java.util.ArrayList;
import java.util.List;
import receipt.*;

public abstract class BaseReport implements Printable {

    public String show(List<BaseReceipt> allReceipts)
    {
        String text = getName();
        int receiptCount = 0;
        int returnReceiptCount = 0;
        double receiptsSum = 0;
        double returnReceiptsSum = 0; 
        for (BaseReceipt receipt : allReceipts) 
        {
            if (receipt.getTypeID() == 1) 
            {
                receiptCount++;
                receiptsSum += receipt.getSum();
            }
            else 
            {
                returnReceiptCount++;
                returnReceiptsSum += receipt.getSum();
            }
        }

        text += "Приход в кассу:\t" + receiptsSum + "\n";
        text += "Чеков: " + receiptCount + "\n";
        text += "Возраты:\t" + returnReceiptsSum + "\n";
        text += "Чеков: " + returnReceiptCount + "\n";
        text += "ИТОГ:\t" + (receiptsSum-returnReceiptsSum) + "\n";
        return text;
    }

    @Override 
    public void print(String text)
    {
        System.out.print(text);
    }
    
    @Override 
    public boolean isPrintable()
    {
        return true;
    }

    protected abstract String getName();
}