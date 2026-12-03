package receipt;

import shift.Printable;

public abstract class BaseReceipt implements Printable {
    public abstract String show();
    public abstract double getSum();
    public abstract int getTypeID();
    public abstract void addNewItem();
    public abstract void deleteItem();
}