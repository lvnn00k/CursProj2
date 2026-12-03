package receipt;

public final class ReturnReceipt extends BaseReceipt {
    private double sum;

    public ReturnReceipt(double receiptSum)
    {
        sum = receiptSum;
    }

    @Override 
    public String show()
    {
        String text = "Возврат прихода:\n\t" + sum + "* 1 = " + sum + "\n";
        text += "ИТОГО:\t\t" + sum + "\n";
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

    @Override 
    public double getSum()
    {
        return sum;
    }

    @Override 
    public int getTypeID()
    {
        return 0;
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