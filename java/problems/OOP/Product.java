package OOP;

public abstract class Product {
    protected String name;
    protected double price;

    public Product (String name, double price) {
        this.name = name;
        this.price = price;
    }

    public abstract void showDetails();
}
