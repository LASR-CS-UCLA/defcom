import java.net.*;
import java.io.*;

class UDPMessenger {
    public static String destStr = new String("127.0.0.1");
    public static InetAddress guiAddr;
    public static int guiPort = 4444;
    public static DatagramSocket ds;
    public static int buffer_size;
    //public static byte buffer[] = new byte[buffer_size];
    public static byte buffer[];

    public static void main(String args[]) throws Exception {
	String payload;
	BufferedReader br = 
	    new BufferedReader(new InputStreamReader (System.in));
	try {
	    guiAddr = InetAddress.getByName(destStr);
	} catch (Exception e) {}
	ds = new DatagramSocket (4451);

	System.out.println("Enter message to send.");
	while (true) {
	    payload = br.readLine();
	    System.out.println(payload);
	    System.out.println(payload.length());
	    System.out.println(payload.getBytes()[0]);
	    ds.send(new DatagramPacket(payload.getBytes(),
				       payload.length(), 
				       guiAddr,
				       guiPort));
	}
    }
    
} // class UDPMessenger
