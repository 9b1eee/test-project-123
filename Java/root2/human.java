import sci.*;
import mat.*;


public class human {
	public static void main(String... args)
	{
		human h1=new human();
		h1.move();
		
		child c1 =new child();
		c1.move();
		c1.add();
		c1.sub();
		
		gc g1=new gc();
		g1.move();
		g1.algebra();
		g1.sub();
		
	
	}
	public void move(){
		System.out.println("i can move form origin");
	}
	
	
}

class child extends human implements math{
	public void move()
	{
		super.move();
		System.out.println("i can run form origin");
	}
	public void add()
	{
		System.out.println("i can add");
	}
	public void sub()
	{
		System.out.println("i can sub");
	}
}
class gc extends child implements advancedmath{
	public void algebra()
	{
		System.out.println("i know algebra");
	}
	
}

	
	

