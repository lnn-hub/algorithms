package OOP;

import java.util.ArrayList;

public class Cart {
    public ArrayList<Product> products;

    public Cart() {
        products = new ArrayList<>();
    }
    
    public void addProduct(Product p) {
        products.add(p);
        System.out.println(p.name + " сагсанд нэмэгдлээ.");
    }

    public double calculateTotal() {
        double total = 0;

        for (Product p : products) {
            total += p.price;
        }

        return total;
    }

    public void showCartDetails() {
        System.out.println("\n--- Сагсан дахь бараанууд ---");
        for (Product p : products) {
            p.showDetails(); // Энд тухайн барааны өөрийнх нь showDetails() ажиллана!
        }
        System.out.println("-----------------------------");
    }
}