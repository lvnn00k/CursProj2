package receipt;
import shift.Printable;

public final class ReturnReceipt extends BaseReceipt implements Printable {
    private double sum;

    public ReturnReceipt(double receiptSum)
    {
        sum = receiptSum;
    }

    @Override 
    public void print()
    {
        String text = "Возврат прихода:\n\t" + sum + "* 1 = " + sum + "\n";
        text += "ИТОГО:\t\t" + sum + "\n";
        System.out.print(text);
    }

    @Override 
    public double getSum()
    {
        return sum;
    }

    @Override 
    public String typeName()
    {
        return "ReceiptReturn";
    }

    @Override 
    public void deleteItem()
    {
        return;
    }

    @Override 
    public void addNewItem()
    {
        return;
    }
}