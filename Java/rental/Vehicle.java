public abstract class vehicle{
	int Vehiclenumber;
	String Brand;
	
	public Vehicle(String vehicleNumber, String brand) 
	{
		this.vehicleNumber = vehicleNumber;
		this.brand = brand;	
	}
	
	void displayVehicle()
	{
		System.out.println("Vehicle Number: " + vehicleNumber);
		System.out.println("Brand: " + brand);
	}
	abstract calculateRent(int days);
}
	
	
	
	
	
