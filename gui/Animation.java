import java.io.*;
import java.awt.*;
import java.net.*;

class Animation {
    int MAXHOSTS;

    final static int NO = 0;
    final static int FROM = 1;
    final static int TO   = 2;
    final static int BOTH = 3;
    final static int MESG_LEN = 100;
    final static int TIMEOUT = 1;

    DatagramSocket ds;

    static DDoSPanel panel; /* there's a one to one association with the panel
			     * and we need to know which one is ours
			     */
    static Graph graph;	     /* same here */

    public Animation(Graph g, DDoSPanel p, int serverPort, String addresses) 
    {
	MAXHOSTS = 200;
	panel = p;
	graph = g;
	System.out.println("Listening on port "+serverPort);
	try {
	ds = new DatagramSocket(serverPort);
	ds.setSoTimeout(TIMEOUT);
	} catch (java.net.SocketException jse)
	    {
	    }
    }
  
    public void ReadTimeUpdate() {
	byte[] buf = new byte[MESG_LEN];
	try {
	    do{
		DatagramPacket dp = new DatagramPacket(buf,MESG_LEN);
		ds.receive(dp);
		if (dp == null || dp.getLength() <= 0)
		    break;
		String s = new String(dp.getData());
		System.out.println("Received "+s+" "+System.currentTimeMillis()/1000+" length "+dp.getLength()+" slen "+s.length());
		UpdateColors(s);
	    }while(true);
	}  catch (java.io.IOException jio)
	    {
	    }
    }

    public void UpdateColors(String i)
    {
	if (!i.equals(""))
	    {
		int pos = 0;
		String rest = i;
		while(rest!=null)
		    {
			try
			    {
				pos = rest.indexOf(" ");
				if (pos < 0)
				    break;

					String temp = rest.substring(0,pos);
					rest = rest.substring(pos+1);
					int kind = (new Integer(temp)).intValue();
					
					if (kind == 1)
					    {
						/* Attack alert message */
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						String sender = temp;
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						String victim = temp;
						/* Take out sequence number */
						rest = rest.substring(pos+1);
						pos = rest.indexOf(",");
						temp = rest.substring(0,pos);
						rest = rest.substring(pos+1);
						panel.handleAlert(sender, victim);
						System.out.println("Attack alert from "+sender+" victim "+victim);
					    }
					else if (kind == 2)
					    {
						/* Rate limit message */
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						String sender = temp; 
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						String victim = temp;
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int rate_limit = (new Integer(temp)).intValue();
						/* Take out sequence number */
						rest = rest.substring(pos+1);
						pos = rest.indexOf(",");
						temp = rest.substring(0,pos);
						rest = rest.substring(pos+1);
						panel.handleRateLimit(sender, victim, rate_limit);
						System.out.println("Rate limit from "+sender+" victim "+victim+" value "+rate_limit);
					    }
					else if (kind == 3)
					    {
						/* IP Flow message from defense node */
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						String sender = temp; 
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						String victim = temp;
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int good = (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int bad = (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int rec =  (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int goodp =  (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int badp = (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int recp = (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int legp = (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int monp = (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int unstp = (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int leg = (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int mon = (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int unst = (new Integer(temp)).intValue();
						/* Take out sequence number */
						rest = rest.substring(pos+1);
						pos = rest.indexOf(",");
						temp = rest.substring(0,pos);
						rest = rest.substring(pos+1);
						panel.handleFlowMessagefromDefenseNode(sender, victim, goodp+badp, recp, good+bad, rec, badp, bad,
										       legp, monp, unstp, leg, mon, unst);
						System.out.println(panel.curtime+ 
								   "Received flow message from "+sender+" to "
								   +victim+" good packets "+goodp+" Bytes "+good+" bad packets "+badp+
								   " Bytes "+bad+" received packets "+recp+" Bytes "+rec);
						
					    }
					else if (kind == 4)
					    {
						/* Rate limit message */
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						String sender = temp; 
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						String child = temp;
						/* Take out sequence number */
						rest = rest.substring(pos+1);
						pos = rest.indexOf(",");
						temp = rest.substring(0,pos);
						rest = rest.substring(pos+1);
						panel.handleChild(sender, child);
					    }
					else if (kind == 5)
					    {
						/* IP Flow message from host */
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						String sender = temp; 
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						String victim = temp;
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int good = (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int bad = (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int rec =  (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int goodp =  (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(" ");
						temp = rest.substring(0,pos);
						int badp = (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						pos = rest.indexOf(",");
						temp = rest.substring(0,pos);
						int recp = (new Integer(temp)).intValue();
						rest = rest.substring(pos+1);
						rest = rest.substring(pos+1);
						panel.handleFlowMessagefromHost(sender, victim, goodp+badp, recp, good+bad, rec, badp, bad);
						System.out.println(panel.curtime+ 
								   "Received flow message from "+sender+" to "+victim+" good packets "+goodp+" Bytes "
								   +good+" bad packets "+badp+
								   " Bytes "+bad+" received packets "+recp+" Bytes "+rec);
						
					    }
				    
			    }
			catch(Exception e)
			    {
				break;
			    }
		    }
			
	    }
    }
}










