import Payment.Payment;

class upi implements Payment {

    public void pay(double amount) {
        System.out.println("Paid " + amount + " using UPI");
    }
}

public class Main {

    public static void main(String[] args) {

        upi u = new upi();

        u.pay(500);
    }
}
