import java.awt.*;
import.awt.event.*;
import java.io.*;

import java.swing.*;

import edu.ucla.cs.defcom.*;

public class Create_Log {

    private RandomAccessFile output;
    
    public write_log() {
	super("Write to random access file");
    }

    /*
     * initialize the Record
     */
    public RandomRecord(String IP_addr, int approved, int monitored, 
			int relation)
	{
	    super(IP_addr, approved, monitored, relation);
	}

    /*
     * writes a record to the file
     */
    public void write (RandomAccessFile file) throws IOException 
       {
	childs child_info;

	child_info = new childs();
	kernel_comm.get_kernel_info(child_info);
	per_peer_per_victim the_victim;
	stampdev the_stampdev;
	per_victim the_per_victim;


	the_victim = new per_peer_per_victim();
	the_stampdev = new stampdev();
	the_per_victim = new per_victim();

	the_victim.setRelation(2);
	the_stampdev.setLegit(133);
	the_stampdev.setMonitor(563);

	child_info.setPeers(the_stampdev);
	child_info.getPeer().setPppv(the_per_victim);
	child_info.getPeer().getPppv().getLegit();

	   writeString(file, IP_addr);
	   file.writeInt( the_stampdev.getLegit() );
	   file.writeInt( the_stampdev.getMonitor());
	   file.writeInt( the_victim.getRelation());
       }


    /*
     * writes a string to a file, max of 15 character for the string
     */

    private void writeString ( RandomAccessFile file, String the_string)
	{
	    StringBuffer buffer = null;

	    if ( the_string != null)
		buffer = new String Buffer(the_string);
	    else
		buffer = new String Buffer(15);
	    buffer.setLength(15);
	    file.writeChars(buffer.toString());
	}
   






}
