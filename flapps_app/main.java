
// java core packages
import java.util.*;
import java.lang.*;

public class main {

    public static void main(String argv[]) {
      //System.out.println(System.mapLibraryName("kernel_comm"));
	
	System.loadLibrary("kernel_comm");
	kernel_comm.init();	
	kernel_comm.get_kernel_info();
	
	while (true) {
	    
	    try {
		Thread.sleep(1000);
	    }
	    catch (InterruptedException interruptedException) {
		System.err.println( interruptedException.toString() );
	    }
	    two_rand_stamps_to_kernel();
	}
    }   

    public static void two_rand_stamps_to_kernel()
    {
	Random r = new Random();
	Random r2 = new Random();
	
	int randval1, randval2;
	
	randval1 = Math.abs( r.nextInt() ) % 1000;
	randval2 = Math.abs( r2.nextInt()*34 ) % 1000;
	
	kernel_comm.set_my_stamp(randval1, randval2);
    }
}
