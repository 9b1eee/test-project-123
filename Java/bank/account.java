package bank;
public class account{
	protected String name;
	protected int accno;
	protected int bal;
	
	public account(String name,int accno,int bal)
	{
		this.name=name;
		this.accno=accno;
		this.bal=bal;
	}
	
	void display_balance()
	{
		System.out.println("Balance: " + bal);
	}
	
	void displayaccount()
	{
		System.out.println("Account Holder: " + name);
		System.out.println("Account Number: " + accno);
		System.out.println("Initial Balance: " + bal);
	}
}


		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
		
