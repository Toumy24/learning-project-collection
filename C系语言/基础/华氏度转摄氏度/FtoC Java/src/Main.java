import java.util.Scanner;

public class Main {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        int fTemp = scanner.nextInt();
        double cTemp = (double) ((fTemp - 32) * 5) / 9;
        System.out.println("Celsius = " + (int)cTemp);
    }
}