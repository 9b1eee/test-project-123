package rental;

class car extends Vehicle implements GPS{
	public car(String vehicleNumber, String brand)
	{
		super(vehicleNumber,brand);
	}
	public double calculateRent(int days) 
	{
		return days * 2000;
	}
	public void showLocation() 
	{
		System.out.println("GPS Location: Bengaluru");
	}
}
