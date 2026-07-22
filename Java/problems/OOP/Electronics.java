package OOP;

public class Electronics extends Product implements Discountable {
    public int warrantyMonths;

    public Electronics(String name, double price, int warrantyMonths) {
        super(name, price);
        this.warrantyMonths = warrantyMonths;
    }

    public void showDetails() {
        System.out.println("Name: " + name + " Price: " + price + " Warranty Months: " + warrantyMonths);
    }

    public void applyDiscount(double percentage) {
        this.price -= percentage;
    }
}
