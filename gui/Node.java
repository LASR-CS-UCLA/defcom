import java.util.*;
import javax.swing.*;
import javax.swing.event.*;
import java.awt.event.*;
import java.awt.*;
import java.awt.geom.*;
import java.io.*;

class Node {

    /* Center coordinates */
    double x;
    double y;
    
    /* Width and height */
    int width; 
    int height;
    
    /* Is this node rate-limited */
    boolean limited;

    /* This is index in node array */
    int externalID; 

    /* IP address in 32 bit notation */
    long address;
    String lbl;
    SummaryPanel spanel;

    /* Victim, router, normal...and a number */
    String type;
    int ID;
    boolean multicast;
    boolean sent_multicast; 
    int multicast_time;

    /* Is TrackPanel open */
    boolean isTracking;
    TrackPanel panel;
    TrackingFrame tf;
    Node Neighbors[];
    int num_neighbors;
    boolean marked;   
    Vector gooddrops;
    Vector baddrops;
    int total_gooddrop;
    int total_baddrop;
    int total_goodpass;
    int total_badpass;
    String label;
    String flagvictim;
    boolean changed;
    boolean alerted;
    Popup popup;
    int rate_limit;

    final static Color agcolor=new Color(255,153,255);
    final static Color viccolor=new Color(250,250,0);
    final static Color classcolor=new Color(0,0,102);
    final static Color clientcolor=new Color(102,255,153);
    final static Color attcolor=new Color(152,0,0);
    final static Color corecolor=new Color(102,0,102);
    final static Color legcolor=new Color(204,204,204);	

    /* Constructor */
    Node()
    {
	isTracking = false;
	panel = null;
	num_neighbors = 0;
	Neighbors = new Node[10];
	limited = false;
	gooddrops = new Vector(10000);
	baddrops = new Vector(10000);
	multicast = false;
	sent_multicast = false;
	flagvictim = new String();
	total_gooddrop = total_baddrop 
	    = total_goodpass = total_badpass = 0;
	changed = false;
	alerted = false;
	rate_limit=0;
    }

    /* Add drop information */
    void insertDrop(int time, int gooddrop, int baddrop)
    {
	if (time>gooddrops.size())
	    {
		gooddrops.setSize(time+1);
		baddrops.setSize(time+1);
	    }
	if (gooddrops.size()<=(time) 
	    || gooddrops.get(time) == null)
	    {
		if (gooddrop > 0)
		    {
			gooddrops.add(time,new Integer(gooddrop));
			total_gooddrop += gooddrop;
		    }
		if (baddrop > 0)
		    {
			baddrops.add(time,new Integer(baddrop));
			total_baddrop += baddrop;
		    }
	    }
    }

    /* Does node have the given interface */
    public boolean hasNeighbor(int id)
    {
	for(int i=0;i<num_neighbors;i++)
	    if (Neighbors[i].externalID == id)
		return true;
	return false; 
    }
    
    /* Add new interface to the node */
    public void addNeighbor(Node n)
    {
	Neighbors[num_neighbors++] = n;
    }
    
    /* Is this node a victim or not */
    public boolean isVictim()
    {
	if (type.equals("victim"))
	    return true;
	else
	    return false;
    }

    public void receivedMulticast(Graphics g, int time)
    {
	multicast = true;
	sent_multicast = false;
	multicast_time = time;
    }


    public void sentMulticast(Graphics g, int time)
    {
	multicast = true;
	sent_multicast = true;
	multicast_time = time;
    }

    /* Find interface leading to another node */
    public int findNeighbor(Node n)
    {
	for (int i=0;i<num_neighbors;i++)
	    if (Neighbors[i]==n)
  		{	
		    return i;
		}	
	return -1;
    }
    
    /* Find next hop to a given destination */
    int findNextHop(int dest)
    {
	marked = true;
	for(int i=0;i<num_neighbors;i++)
	    {
		if(Neighbors[i].externalID == dest)
		    return Neighbors[i].externalID;
		else if(Neighbors[i].marked==false)
		    {
			if(Neighbors[i].findNextHop(dest) != -1)
			    return Neighbors[i].externalID;
		    }
	    }
	return -1;
    }
    
    /* Draw the node on the panel */
    public void paintNode(Graphics g, boolean visible, int curtime, double scale)
    {

	FontMetrics fm = g.getFontMetrics();
	int x = (int) ((double) this.x * scale);
	int y = (int) ((double) this.y * scale);
	
	if (type.startsWith("alertgen"))
		g.setColor(agcolor);
	else if (type.startsWith("victim"))
	    g.setColor(viccolor);
	else if (type.startsWith("classifier"))
	    g.setColor(classcolor);
	else if (type.startsWith("client"))
	    g.setColor(clientcolor);
	else if (type.startsWith("attacker"))
	    g.setColor(attcolor);	
	else if (type.startsWith("core"))
	    g.setColor(corecolor);	
	else if (type.startsWith("legacy"))
	    g.setColor(legcolor);	
	
	width = (int)(30*scale);
	height = (int)(20*scale);
	
	if (!visible)
	    {
    		g.clearRect(x - width/2, y - height / 2, width, height);
		return;
	    }
	if (type.startsWith("classifier") || 
	    type.startsWith("alertgen") ||
	    type.startsWith("core") ||
	    type.startsWith("legacy"))  
	    g.fillOval(x - width/2, y - height/2, width, height);
	else
	    g.fillRect(x - width/2, y - height/2, width, height);

	g.setColor(Color.black);

	if (type.startsWith("classifier") || 
	    type.startsWith("alertgen") ||
	    type.startsWith("core") ||
	    type.startsWith("legacy"))  
	    {
		if (alerted)
		    {	  
			g.setColor(Color.red);
			g.fillOval(x-5, y-5, 10, 10);
			g.setColor(Color.black);
		    }
		g.drawOval(x - width/2, y - height/2, width-1, height-1);
	    }
	else
	    g.drawRect(x - width/2, y - height /2, width-1, height-1);

	g.drawString(""+lbl,x,y+height/2+fm.getAscent());

	/* Handle alerts if needed */
       if (flagvictim.equals("none"))
	   {
	       g.setColor(Color.white);
	       g.fillOval(x+width/2, y-height/2-10,10,10);
	       flagvictim="";
	       changed = false;
	   }
       else if (!flagvictim.equals(""))
	   {
	       g.setColor(Color.red);
	       g.fillOval(x+width/2, y-height/2-10,10,10);
	       flagvictim = "none";
	   }
    }
}


















