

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
		
		buffer[0] = (new Integer("1")).byteValue();
		System.arraycopy(VicAddr.getAddress(), 0, buffer, 1, 4);

		// I can't get java to turn 6000 in hex (0x1770) to a C style char

		//		System.arraycopy((String.valueOf(Integer.valueOf("6000",16))).getBytes(), 0, buffer, 5, 4);
		//		System.arraycopy((Integer.toHexString(6000)).getBytes(), 0, buffer, 5, 4);
		//		System.arraycopy((new String (Integer.toHexString(6000)).toCharArray()), 0, buffer, 5, 4);

		/*
			buffer[1] = (byte) 0x83;
			buffer[2] = (byte) 0xb3;
			buffer[3] = (byte) 0xbd;
			buffer[4] = (byte) 0x6e;
		*/
		buffer[5] = (byte) 0x70;
		buffer[6] = (byte) 0x17;
		buffer[7] = (byte) 0x00;
		buffer[8] = (byte) 0x00;



		System.out.println("Sending 9 byte AttackAlert " + String.valueOf(buffer) +
											 " to " + DestAddr.getHostAddress());
	 
		ds = new DatagramSocket();
		ds.send(new DatagramPacket(buffer,
															 buffer.length,
															 DestAddr, 
															 DestPort)); 
		

	}
		
} // class AttackAlert
