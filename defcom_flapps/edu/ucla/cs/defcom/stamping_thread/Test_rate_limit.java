


package edu.ucla.cs.defcom.stamping_thread;

import java.lang.*;
import java.util.*;
import java.io.*;

import edu.ucla.cs.defcom.defcom.*;



public class Test_rate_limit
{
    public static void main(String[] args) 
    {
	int IP = 12343;
	int bw = 100;
	int rate_limit_received_from_parent = 1;

	System.loadLibrary("Rate_limit");
	
	Rate_limit.rate_limit_receive_and_send(IP,bw, 
                                    rate_limit_received_from_parent);  
    }        
}
