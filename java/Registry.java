package shift;

import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;

public final class Registry<T extends Printable> {
    public final List<T> items = new ArrayList<>();

    public void add(T newItems)
    {
       items.add(newItems); 
    }

    public T getByID(int id)
    {
         if (id >= items.size() || id < 0)
        {
            return null;
        }
        return items.get(id);
    }
}