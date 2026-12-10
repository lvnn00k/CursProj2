package shift;

import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;
import java.util.Comparator;

public final class Registry {
    private static final List<Printable> items = new ArrayList<>();;

    public static void add(Printable newItems)
    {
       items.add(newItems); 
    }

    public static List<Printable> getArray()
    {
        return items;
    }

    public static void printAllData()
    {
        items.sort(Comparator.comparing(Printable::typeName));
        for (var item : items)
        {
            System.out.println("-------------------------------");
            item.print();
        }
    }
}