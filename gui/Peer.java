import java.awt.*;
import java.awt.geom.*;
import java.util.*;

class Peer {
    int from, to;
    int parent, child;
    Node fromnode, tonode;
    Color peer_color = Color.blue; 
    Color parent_color = new Color(150,0,150); 
    Color child_color = new Color(250,0,250); 

    public Peer(Node f, Node t)
    {
	fromnode = f;
	tonode = t;
	parent = -1;
	child = -1;
    }
    
}

