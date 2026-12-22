package receipt;

import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;
import shift.Printable;

public final class Receipt extends BaseReceipt implements Printable {
    private List<ReceiptItem> items = new ArrayList<>();

    private boolean isReceiptEmpty() 
    {
        if (items.isEmpty()) {
            System.out.println("Чек пуст");
            return true;
        }
        return false;
    }

    @Override 
    public void print()
    {
        if (isReceiptEmpty())
        {
            System.out.println("Невозможно напечатать чек");
            return;
        }
        String text = "";

        for (ReceiptItem item : items) 
        {
            text += item + "\n";
            text += "НДС " + item.getNds() + "\n";;
        }

        System.out.print(text);
        System.out.printf("ИТОГО:\t\t%f\n", getSum());
        
    }

    @Override 
    public void addNewItem()
    {
        Scanner scanner = new Scanner(System.in);
        int input;
        boolean cont = true;
        while (cont) 
        {
            cont = false;
            System.out.print("1. Существующий товар\n");
            System.out.print("2. Ввести товар вручную\n"); 
            System.out.print("Выберите пункт: ");
            input = scanner.nextInt();
            switch (input) {
            case 1:
                productFromArray();
                break;
            case 2:
                newProduct();
                break;
            default:
                cont = true; 
                break;
            }
        }
    }

    private void productFromArray()
    {
        List<Product> products = Products.array;
        System.out.println("Список товаров: ");
        int i = 1;
        for (Product item : products) 
        {
            System.out.println("  " + i + ") " + item);
            i++;
        }
        int number = ConsoleInput.getData("Укажите номер товара", "Такого товара не существует.", Integer::parseInt, x -> x > 0 && x <= Products.array.size());
        int count = ConsoleInput.getData("Количество", "Количесвто не может быть меньше 1.", Integer::parseInt, x -> x > 0);
        items.add(new ReceiptItem(Products.array.get(number-1), count));
    }

    private void newProduct()
    {
        int nds = 0;
        String name = ConsoleInput.getData("Название", "Название товара не может быть пустой строкой.", s -> s, s -> !s.isEmpty());
        double price = ConsoleInput.getData("Цена", "Цена не может быть меньше 0.", Double::parseDouble, x -> x > 0);
        int count = ConsoleInput.getData("Количество", "Количесвто не может быть меньше 1.", Integer::parseInt, x -> x > 0);
        items.add(new ReceiptItem(new Product(name, price, nds), count));
    }

    @Override 
    public void deleteItem() 
    {
        if (isReceiptEmpty()) return;

        int number = ConsoleInput.getData("Введите номер который хотите удалить", "Позиции с таким номером нет.", Integer::parseInt, x -> x > 0 && x <= this.items.size());
        ReceiptItem item = items.remove(number-1);
        item.close();

    }

    @Override 
    public String typeName() 
    {
        return "Receipt";
    }
        

    @Override 
    public double getSum()
    {
        double sum = 0;
        for (ReceiptItem item : items)
        {
            sum += item.getSum();
        } 

        return sum;
    }

}