package OOP;

public class Clothing extends Product {
    public String size;

    public Clothing (String name, double price, String size) {
        super(name, price);
        this.size = size;
    }

    public void showDetails() {
        System.out.println("Name: " + name + " Price: " + price + " Size: " + size);
    }

    public void applyDiscount(double percentage) {
        this.price -= percentage;
    }
}
