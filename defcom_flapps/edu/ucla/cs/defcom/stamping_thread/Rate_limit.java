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
    public static void rate_limit_receive_and_send(int victim_IP, int bw, int reate_limit_received_from_parent)
    {
	
	
	if (rate_limit_received_from_parent)
	    set_victim_and_rl(victim_IP, bw);
	
	// need to count the number of peers that are children (N)
	// i need to see how i can figure out getPeers from SWIG to count
	// the number of child peers in the peers array in stampdev
	
    // relation = child_info.getPeers().getPppv().getRelation();
	// bandwidth = child_info.getPeers().getPppv().getBw(); // untested
	
	// bw/=N;
	
	// send rate limit request to N children via FLAPPS for rate bw = X/N
	// this part is for you Vishwa
    }
}
