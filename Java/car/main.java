import packages.wheel;
import packages.sunroof;
import packages.engine2;
import packages.steering;
import packages.trunk;

class v8engine implements engine2{

	public void start()
	{
		System.out.println("using V8engine");
		System.out.println(" V8engine started");
	}
	public void stop()
	{
		System.out.println("V8engine stoped");
	}
};
class v12engine implements engine2{

	public void start()
	{
		System.out.println("using V2engine");
		System.out.println("V2engine started");
	}
	public void stop()
	{
		System.out.println("V12engine stoped");
	}
};

class battery implements engine2{

	public void start()
	{
		System.out.println("using battery");
		System.out.println("car started");
	}
	public void stop()
	{
		System.out.println("car stoped");
	}
};

class mrf implements wheel{

	public void turn_right()
	{
		System.out.println("using mrf wheel");
		System.out.println("wheel turning towards right");
	}
	public void turn_left(){
		System.out.println("wheel turning towards left");
	}
	
};

class jrs implements wheel{

	public void turn_right()
	{
		System.out.println("using jrs wheel");
		System.out.println("wheel turning towards right");
	}
	public void turn_left(){
		System.out.println("wheel turning towards left");
	}
	
};


class automatic implements trunk{
	public void open()
	{
		System.out.println("after pressing the button trunk opens");
	}
	public void lock(){
		System.out.println("after pressing the button trunk gets locked");
	}
};

class slide_sunroof implements sunroof{
	public void open()
	{
		System.out.println("sunroof slide's outwards");
	}
	public void close()
	{
		System.out.println("sunroof slide's inwards");
	}
};

class open_roof implements sunroof{
	public void open()
	{
		System.out.println("roof is opened outwards");
	}
	public void close()
	{
		System.out.println("roof is opened inwards");
	}
};

class electric {
	battery engine = new battery();
	mrf tyre=new mrf();
	slide_sunroof roof=new slide_sunroof();
	public void on()
	{
	
        	engine.start();
        	tyre.turn_right();
        	tyre.turn_left();
       		roof.open();
        	roof.close();
        	engine.stop();
        }
 };
 
 public class main{
 	public static void main(String[] args)
 	{
 		electric car=new electric();
 		car.on();
 	}
 }
 
