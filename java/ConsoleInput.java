package receipt;

import java.util.Scanner;
import java.util.function.Predicate;
import java.util.function.Function;

public final class ConsoleInput {
    private static final Scanner scanner = new Scanner(System.in);

    // private ConsoleInput() {}

    public static <T> T getData(String param,
                                String err,
                                Function<String, T> parser,
                                Predicate<T> validator) {
        while (true) {
            System.out.print(param + ": ");
            String line = scanner.nextLine().trim();

            T value;
            try {
                value = parser.apply(line);
            } catch (RuntimeException e) {
                System.out.println(err);
                continue;
            }

            if (validator == null || validator.test(value))
                return value;

            System.out.println(err);
        }
    }

}