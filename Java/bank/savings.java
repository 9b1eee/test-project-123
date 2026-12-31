package bank;
import bank.*;
public class savings extends account implements Withdrawable,Depositable{
	public savings(String name,int accno,int bal)
	{
		super(name,accno,bal);
	}
	public void deposite(double amount)
	{
		if(amount>0)
		{
			bal=bal+amount;
			System.out.println("deposited "+amount+"rs ");
		}
		else
		{
			System.out.println("no negetive deposites");
		}
	}
	public void Withdraw(double amount)
	{
		if(bal>amount)
		{
			bal=bal+amount;
			System.out.println("withdrawel "+amount+"rs ");
		}
		else
		{
			System.out.println("balance is less");
		}
	}
}
