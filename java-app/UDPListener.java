import java.net.*;
import java.io.*;

class UDPListener {
    public static InetAddress guiAddr;
    public static int guiPort = 4444;
    public static DatagramSocket ds;
    public static int buffer_size = 1024;
    public static byte buffer[] = new byte[buffer_size];

    public static void main(String args[]) throws Exception {
	ds = new DatagramSocket (guiPort);

	while (true) {
	    DatagramPacket p = 
		new DatagramPacket(buffer, buffer.length);
	    ds.receive(p);
	    //System.out.println(p.getLength());
	    System.out.println(new String(p.getData(), 0, p.getLength()));
	}
    }
    
} // class UDPMessenger
