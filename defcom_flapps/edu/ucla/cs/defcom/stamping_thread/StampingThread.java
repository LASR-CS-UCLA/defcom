package edu.ucla.cs.defcom.stamping_thread;

import java.lang.*;
import java.util.*;
import java.io.*;

import edu.ucla.cs.defcom.*;
import edu.cs.ucla.defcom.defcom_flapps.Demo;
import edu.cs.ucla.defcom.defcom_flapps.DemoService;


/*
 * StampingThread extends the Thread class
 * stop_running() will terminate the thread
 * run() runs the thread once it is started
 */

public class StampingThread extends Thread
{
    boolean		thread_terminate;
    Demo demo;

    public StampingThread(Demo demo1)
  {
    super();
    demo = demo1;
    thread_terminate = false;
  }

  public void stop_running()
  {
    thread_terminate = true;
  }

  public void run()
  {
    System.out.println("StampingThread starts.");

    while (!thread_terminate) {
      // Do something useful, like poll the kernel...
	 /*
	 * a while loop that continually sleeps in a try-catch expression and 
	 * then calls the two_rand_stamps_to_kernel() function
	 * that generates 2 random variables and sends them to 
	 * set the own stamp of the current node.
	 */
	while (true) {
	    try {
		Thread.sleep(1000);
	    }
	    catch (InterruptedException interruptedException) {
		System.err.println( interruptedException.toString() );
	    }
	    two_rand_stamps_to_kernel();
/*
	Appendlog TheAppendlog;
	TheAppendlog = new Appendlog();

	File A_file;
	A_file = new File("log");

	RandomAccessFile RandFile;
	try {
		RandFile = new RandomAccessFile(A_file,"rw");	
	
		try {
			TheAppendlog.write(RandFile);
		}
		catch (IOException iOException) {
			System.err.println(iOException.toString());
		}
	}
	catch (FileNotFoundException fileNotFoundException) {
		System.err.println(fileNotFoundException.toString() );
	}

*/	

	}
    }

    // Thread halts when this method returns... !!!
  }


    /*
     * generates 2 random variables and sends them to set_my_stamp()
     * which sets the current stamp of the current node
     */
    public static void two_rand_stamps_to_kernel()
    {
	Random r = new Random();
	
	int randval1, randval2;
	
	randval1 = Math.abs( r.nextInt() ) % 1000;
	randval2 = Math.abs( r.nextInt()*34 ) % 1000;
	
	synchonized(demo){
	    kernel_comm.set_my_stamp(randval1, randval2);
	    Iterator it = demo.getDemoService().getPeerNames();
	    
	}
    }
}
