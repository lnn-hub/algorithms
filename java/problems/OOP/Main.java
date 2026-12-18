package OOP;

public class Main {
    enum OrderStatus {
        PENDING,
        SHIPPED,
        DELIVERED
    }

    public static void main(String[] args) {
        Cart myCart = new Cart();

        Electronics laptop = new Electronics("MacBook Pro", 2000.0, 12);
        Electronics phone = new Electronics("iPhone 15", 1000.0, 24); 

        System.out.println("=== Дэлгүүр ажиллаж эхэллээ ===");

        myCart.addProduct(laptop);
        myCart.addProduct(phone);

        myCart.showCartDetails();
        System.out.println("Нийт төлөх дүн: $" + myCart.calculateTotal());

        OrderStatus status = OrderStatus.PENDING;
        System.out.println("\n=== Захиалгын төлөв ===");

        switch (status) {
            case PENDING:
                System.out.println("Төлөв: Хүлээгдэж буй. Таны захиалга амжилттай баталгаажлаа!");
                break;
            case SHIPPED:
                System.out.println("Төлөв: Хүргэлтэд гарсан.");
                break;
            case DELIVERED:
                System.out.println("Төлөв: Хүргэгдсэн. Танд баярлалаа!");
                break;
        }
    }
}