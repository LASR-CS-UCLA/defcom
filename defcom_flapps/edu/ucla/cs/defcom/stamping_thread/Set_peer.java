package edu.ucla.cs.defcom.stamping_thread;

import java.lang.*;
import java.util.*;
import java.io.*;

import edu.ucla.cs.defcom.defcom.*;

public class Set_peer
{
    public static void two_rand_stamps_for_peers(String peer, int approved, int monitored)
    {
	
	StringTokenizer tok = new StringTokenizer(peer,".");
	if(tok.countTokens() != 4){
	    System.out.println("Peer IP address invalid");
	    return;
	}
	int converted_peer = new Integer(tok.nextToken()).intValue() << 24;
	converted_peer += new Integer(tok.nextToken()).intValue() << 16;
	converted_peer += new Integer(tok.nextToken()).intValue() << 8;
	converted_peer += new Integer(tok.nextToken()).intValue();
	
	
        kernel_comm.set_peer_stamp(converted_peer,approved,monitored);
    }
}
