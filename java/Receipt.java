package receipt;

import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;

public final class Receipt extends BaseReceipt {
    private List<ReceiptItem> items = new ArrayList<>();
    private boolean printable = false; 

    private boolean isReceiptEmpty() 
    {
        if (items.isEmpty()) {
            System.out.println("Чек пуст");
            printable = false;
            return true;
        }
        printable = true;
        return false;
    }

    @Override 
    public boolean isPrintable() 
    {
        return printable;
    }

    @Override 
    public void print(String text)
    {
        if (isPrintable()) 
        {
            System.out.print(text);
            System.out.printf("ИТОГО:\t\t%f\n", getSum());
            return;
        }
        System.out.println("Невозможно напечатать чек");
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
        int number, count;
        Scanner scanner = new Scanner(System.in);

        while(true) 
        {
            System.out.print("Укажите номер товара: ");
            number = scanner.nextInt();

            if (number > 0 && number <= Products.array.size()) {
                break;
            }
            System.out.println("Такого товара не существует.");
        }
        while(true)
        {
            System.out.print("Количество: ");
            count = scanner.nextInt();

            if (count > 0) {
                break;
            }
            System.out.println("Количесвто не может быть меньше 1.");
        }

        items.add(new ReceiptItem(Products.array.get(number-1), count));
    }

    private void newProduct()
    {
        int nds = 0, count;
        double price;
        String name;
        Scanner scanner = new Scanner(System.in);
        while(true)
        {
            System.out.print("Название: ");
            name = scanner.nextLine();

            if (name.length() > 0) {
                break;
            }
            System.out.println("Название товара не может быть пустой строкой.");
        }
        while(true)
        {
            System.out.print("Цена: ");
            price = scanner.nextInt();

            if (price > 0) {
                break;
            }
            System.out.println("Цена не может быть меньше 0.");
        }
        while(true)
        {
            System.out.print("Количество: ");
            count = scanner.nextInt();

            if (count > 0) {
                break;
            }
            System.out.println("Количесвто не может быть меньше 1.");
        }
        items.add(new ReceiptItem(new Product(name, price, nds), count));
    }

    @Override 
    public void deleteItem() 
    {
        if (isReceiptEmpty()) return;

        Scanner scanner = new Scanner(System.in);
        int number;
        while(true)
        {
            System.out.print("Введите номер который хотите удалить: ");
            number = scanner.nextInt();

            if (number > 0 && number <= items.size()) {
                break;
            }
            System.out.println("Позиции с таким номером нет.");
        }

        ReceiptItem item = items.remove(number-1);
        item.close();

    }

    @Override 
    public int getTypeID() 
    {
        return 1;
    }
        
    @Override 
    public String show()
    {
        String text = "";
        if (isReceiptEmpty()) return text;

        for (ReceiptItem item : items) 
        {
            text += item + "\n";
            text += "НДС " + item.getNds() + "\n";;
        }
        return text;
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