package edu.ucla.cs.defcom.stamping_thread;

import java.awt.*;
import java.awt.event.*;
import java.io.*;
import java.lang.String;

import javax.swing.*;

import edu.ucla.cs.defcom.defcom.*;

public class Appendlog {

    //private RandomAccessFile output;
    
    public void write_log() {
	//super("Write to random access file");
    }

    /*
     * initialize the Record
     */
    public void RandomRecord(String IP_addr, int approved, int monitored, 
			int relation)
	{
	    //super(IP_addr, approved, monitored, relation);
	}

    /*
     * writes a record to the file
     */
    public void write (RandomAccessFile file) throws IOException 
       {
	/*
	* This declares a child structure
	*/
	   childs child_info;
	
	String IPaddr;
	
	IPaddr = new String ("131.153.453.347");
	int approved = -1, monitored = -1, relation = -1;
	
	/*
	* This gets the kernel information
	*/
	/*
	  child_info = new childs();
	kernel_comm.get_kernel_info(child_info);
	per_peer_per_victim the_victim;
	stampdev the_stampdev;
	per_victim the_per_victim;

	the_victim = new per_peer_per_victim();
	the_stampdev = new stampdev();
	the_per_victim = new per_victim();
	*/
	//the_stampdev.setLegit(133);
	//the_stampdev.setMonitor(563);

	/*
	* This sets the Peers to test it out
	*/
	//child_info.setPeers(the_stampdev);
	//child_info.getPeers().setPppv(the_victim);
	//child_info.getPeers().setLegit(4);
	//int four = intToString(4);
	
	//System.out.println(child_info.getPeers().getLegit());
	//approved = child_info.getPeers().getLegit();
	//System.out.println(approved);
	//child_info.getPeers().setMonitor(9);
	//monitored = child_info.getPeers().getMonitor();
	
	//child_info.getPeers().getPppv().setRelation(2);

	//relation = child_info.getPeers().getPppv().getRelation();

	/*
	* This prints to a file the data
	*/
	/*
	writeString(file, IPaddr);
	file.writeChars("\t");
	file.writeChars( intToString(approved));// child_info.getPeers().getLegit() );
	file.writeChars("\t");
	file.writeChars( intToString(monitored) );
	file.writeChars("\t");
	file.writeChars( intToString(relation) );
	file.writeChars("\n");
	*/
	}

     

    /*
     * writes a string to a file, max of 15 character for the string
     */

    private void writeString ( RandomAccessFile file, String the_string) throws IOException
	{
	    StringBuffer buffer = null;

	    if ( the_string != null)
		buffer = new StringBuffer(the_string);
	    else
		buffer = new StringBuffer(15);
	    buffer.setLength(15);
	    file.writeChars(buffer.toString() );
	}
    
    private static String intToString(int n) {
	String result = "";
	String sign = "";
	
	if (n < 0) {
	    sign = "-";
	    n = -n;
	}
	
	do {
	    result = n % 10 + result;
	    n /= 10;
	} while (n > 0);
	
	return sign + result;
} 

}
