//This class contains the names of the peers of the DefCOM node and the network interfaces connected to these peers.
//NOTE: The names and network interfaces are not necessarily in the same order!!

package edu.ucla.cs.defcom.defcom_flapps;

import java.lang.String;
import java.util.HashSet;
import java.util.Iterator;

import org.aero.JFLAPPS.Base.NetIntf;

class PeerInfo{
    //HashSet to hold names of peers
    private HashSet peerName;
    //HashSet to hold NetIntf objects of network interfaces to peers
    private HashSet peerNetInterface;
    
    public PeerInfo(){
	peerName = new HashSet();
	peerNetInterface = new HashSet();
	
	//Clear HashSets
	peerName.clear();
	peerNetInterface.clear();
	
    }

    //Add peer name to Set of Peer Names
    //Return false if Name already exists in set
    public boolean addName(String name){
	return peerName.add(name);
    }

    //Add Network interface object to Set of Peer Network Interfaces
    //Return false if Network Interface already exists in set
    public boolean addNetIntf(NetIntf netInt){
        return peerNetInterface.add(netInt);
    }

    //Returns an iterator object over the peer names
    public Iterator peerNames(){
	return peerName.iterator();
    }

    //Returns an iterator object over the peer network interfaces
    public Iterator peerNetIntfs(){
        return peerNetInterface.iterator();
    }
    
    //Returns true if set of peer names contains the name passed in as an argument
    public boolean containsName(String name){
	return peerName.contains(name);
    }
}
