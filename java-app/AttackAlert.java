

import java.net.*;
import java.io.*;

class AttackAlert {

	public static InetAddress DestAddr;
	public static InetAddress VicAddr;
	public static int DestPort = 7777;
	public static DatagramSocket ds;
	public static int buffer_size = 9;
	public static byte buffer[] = new byte[buffer_size];
	
	public static void main(String args[]) throws Exception {

		// Default initial alarm: 131.179.187.107
		// Default victim: 131.179.189.110

		if (args.length >= 2) {
			DestAddr = InetAddress.getByName(args[0]);
			VicAddr = InetAddress.getByName(args[1]);
		}	else if (args.length == 1) {
			System.out.println("Usage:");
			System.out.println("\t java AttackAlert [DestinationIP VictimIP]");
			System.out.println("Example (these are the defaults): ");
			System.out.println("\tjava AttackAlert 131.179.187.107 131.179.189.110");
		}	else {
			DestAddr = InetAddress.getByName("131.179.187.107");
			VicAddr = InetAddress.getByName("131.179.189.110");
		}

		// build the packet... format is:
		// "1(1 byte) ipaddr(4 bytes) 6000(4 bytes)"

		System.arraycopy((new String("1")).getBytes(), 0, buffer, 0, 1);
		System.arraycopy(VicAddr.getAddress(), 0, buffer, 1, 4);
		System.arraycopy((new String("6000")).getBytes(), 0, buffer, 5, 4);
		

		System.out.println("Sending 9 byte AttackAlert " + new String(buffer) +
											 " to " + DestAddr.getHostAddress());
	 
		ds = new DatagramSocket();
		ds.send(new DatagramPacket(buffer,
															 buffer.length,
															 DestAddr, 
															 DestPort)); 
		

	}
		
} // class AttackAlert
