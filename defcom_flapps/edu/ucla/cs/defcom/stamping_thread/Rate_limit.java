/*
 * Rate Limit propagation
 *
 *
 */


package edu.ucla.cs.defcom.stamping_thread;

import java.lang.*;
import java.util.*;
import java.io.*;

import edu.ucla.cs.defcom.defcom.*;



public class Rate_limit
{
    static int MAXPEERS;

    public Rate_limit()
    {
	super();
	MAXPEERS = 4;
    }

    public class Needed_info {
	int relation;
	int bandwidth;	    
    };
    
    public static void rate_limit_receive_and_send(int victim_IP, int bw, 
                                     int rate_limit_received_from_parent)
    {
	int bandwidth= 0;

	System.loadLibrary("kernel_comm");
	kernel_comm.init();
	
	/*
	 * declares a childs struct called child_info and gets a struct from
	 * the C side which has all the childs information
	 */
	childs child_info;
	
	child_info = new childs();
	kernel_comm.get_kernel_info(child_info);
	
	if (rate_limit_received_from_parent == 1)
	    kernel_comm.set_victim_and_rl(victim_IP, bw);

	/* need to count the number of peers that are children (N)
	 * i need to see how i can figure out getPeers from SWIG to count
	 * the number of child peers in the peers array in stampdev
	 */

	int N;
	N = child_info.getCount();
	System.out.print("The number of peers: ");
	System.out.println(N);
	
	Needed_info the_info[] =  new Needed_info[MAXPEERS]; 



	int i;
	int relation[] =  new int[5];
	int new_bandwidth[] =  new int[5];
	
	for ( i=0; i < N;i++) {
	
	    /*
	     * puts the relation and bandwidth information into the_info
	     * data structure of type Needed_info, declared in this class
	     */
	
	/* Test to see if the setting and getting is working with peer arrays
	 */   
	child_info.getPeers()[i].getPppv().setRelation(2);
	child_info.getPeers()[i].getPppv().setBw(200); 
	    
	relation[i] = child_info.getPeers()[i].getPppv().getRelation();
	    bandwidth = child_info.getPeers()[i].getPppv().getBw(); 
	    bandwidth/=N;
	   
	   new_bandwidth[i] = bandwidth;
 
	    /* print out the information
	     *
	     */
	    
	    System.out.print("\nRelation[");
	    System.out.print(i);
	    System.out.print("]: ");
	    System.out.println(relation[i]);
	    
	    System.out.print("Bandwidth[");
	    System.out.print(i);
	    System.out.print("]: ");
	    System.out.println(new_bandwidth[i]);
	    
	    //System.out.println("\n");

	    /* send rate limit request to 
	     * N children via FLAPPS for rate bw = X/N
	     * this part is for you Vishwa
	     */
	}
    }
}
