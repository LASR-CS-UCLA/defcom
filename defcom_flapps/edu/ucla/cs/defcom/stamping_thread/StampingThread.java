package edu.ucla.cs.defcom.stamping_thread;

import java.lang.*;
import java.util.*;
import java.io.*;

import edu.ucla.cs.defcom.defcom.*;
import edu.ucla.cs.defcom.defcom_flapps.Demo;
import edu.ucla.cs.defcom.defcom_flapps.DemoService;
import edu.ucla.cs.defcom.defcom_flapps.DemoAppData;
import org.aero.JFLAPPS.Base.NetIntf;
import org.aero.JFLAPPS.Base.Service;
import org.aero.JFLAPPS.ForwardHeaderType;
import org.aero.JFLAPPS.Base.NSpaceChain;
import org.aero.JFLAPPS.Base.NSpaceElem;
import org.aero.JFLAPPS.StringComponent;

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
	try {
	    Thread.sleep(2000);
	}
	catch (InterruptedException interruptedException) {
	    System.err.println( interruptedException.toString() );
	}
	/*
	 * generates 2 random variables and sends them to set_my_stamp()
	 * which sets the current stamp of the current node
	 */
	
	DemoService	service_obj = demo.getDemoService();

	Random r = new Random();
	
	int randval1, randval2;
	
	randval1 = Math.abs( r.nextInt() ) % 1000;
	randval2 = Math.abs( r.nextInt()*34 ) % 1000;
	
	kernel_comm.set_my_stamp(randval1, randval2);
	Iterator it = service_obj.getPeerNetIntfs();
	//Manufacture a decomposed name
	NSpaceChain decomp_name = new NSpaceChain();
	
	//Send handshake message
	decomp_name.add(new NSpaceElem(new StringComponent("timestamp")));
	
	while(it.hasNext()){
	    service_obj.send_direct_via((NetIntf)it.next(),decomp_name, Service.default_context, new DemoAppData(service_obj.getmyName() + " " + randval1 + " " + randval2),ForwardHeaderType.APP_REQUEST);
	}
    }
  } 
    public static void stamps_from_peer(String peer, int approved, int monitored)
    {
	
	StringTokenizer tok = new StringTokenizer(peer,".");
	if(tok.countTokens() != 4){
	    System.out.println("Peer IP address invalid");
	    return;
	}
	long converted_peer = new Integer(tok.nextToken()).intValue() << 24;
	converted_peer += new Integer(tok.nextToken()).intValue() << 16;
	converted_peer += new Integer(tok.nextToken()).intValue() << 8;
	converted_peer += new Integer(tok.nextToken()).intValue();
	
	
        kernel_comm.set_peer_stamp(converted_peer,approved,monitored);
	
	
    }
}
