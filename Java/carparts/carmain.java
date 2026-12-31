import car2.engine;
import car2.horn;
import car2.ac;
import car2.features;
import car2.wheel;


class car implements ac, engine,horn,wheel,features {
	public void type() {
        	System.out.println("suv");
    	}
    	public void engine_on() {
        	System.out.println("engine is onn!!!!");
    	}
	public void model() {
        	System.out.println("suv 300");
    	}
	public void startrotating(){
        	System.out.println("wheel started rotating");
        }
        
    	public void seates () {
        	System.out.println("it is a 4 seater");
    	}
    	
    	public void sound_on() {
    	    	System.out.println("!!!honk!!!");
    	}
    	
    	public void fuel_type(){
    	    	System.out.println("petrol");
    	}
    	
    	public void neutral() {
        	System.out.println("engine in neutral ");
    	}
    	
    	public void engine_off() {
        	System.out.println("engine off");
    	}
   	public void stoprotating(){
        	System.out.println("wheel stoped rotating");
        }
        public void ac_on() {
        	System.out.println("AC is on");
   	}
        public void ac_off() {
        	System.out.println("AC is off");
   	}
}
public class carmain {
	public static void main(String[] args)
    	{
    		car Car1 = new car();
        	Car1.engine_on();
        	Car1.sound_on();
	}
}
