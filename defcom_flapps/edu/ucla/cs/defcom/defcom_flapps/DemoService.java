/*------------------------------------------------------------------------
 * DemoService.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: DemoService.java,v 1.3 2003/12/09 05:37:13 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/DemoService.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief Demo Service object
 */

package edu.ucla.cs.defcom.defcom_flapps;

import java.lang.Comparable;
import java.lang.Integer;

import java.util.StringTokenizer;
import java.util.TreeMap;
import java.util.Iterator;
import java.util.NoSuchElementException;

import java.awt.*;
import java.awt.event.*;
import javax.swing.*;

import org.aero.JFLAPPS.*;

import org.aero.JFLAPPS.Base.Layer;
import org.aero.JFLAPPS.Base.Service;
import org.aero.JFLAPPS.Base.MsgLogger;
import org.aero.JFLAPPS.Base.InputAdaptor;
import org.aero.JFLAPPS.Base.OutputAdaptor;
import org.aero.JFLAPPS.Base.NSpaceChain;
import org.aero.JFLAPPS.Base.NSpaceElem;
import org.aero.JFLAPPS.Base.name_representation;
import org.aero.JFLAPPS.Base.ForwDirective;
import org.aero.JFLAPPS.Base.ForwardToken;
import org.aero.JFLAPPS.Base.app_data_tag;
import org.aero.JFLAPPS.Base.NetIntf;

import org.aero.JFLAPPS.Inet.*;

import edu.ucla.cs.defcom.stamping_thread.StampingThread;
import edu.ucla.cs.defcom.defcom.kernel_comm;
/// Demo Service object
/**
 * @ingroup jni_impl
 */

public class DemoService
    extends JService
    implements NetIntfEvent
{
  /// The service's namespace
  public static final String NAMESPACE = "__demo__";
  /// The default string delimeter character
  String	tok_delimeter_;
  /// The default wildcard string
  String	tok_wildcard_;
  /// The resource collection
  TreeMap	resources_;
  /// Outstanding request queue
  TreeMap	requests_;
    /// Name of DefCOM node
    String node_name;
    /// Set of peer names and network interfaces connecting to them
    PeerInfo peers;

  /// Constructor
  /**
   * The constructor initializes the default delimeter, used for
   * tokenizing names via StringTokenizer, to ".", and the default
   * wildcard to "*".
   */

    public DemoService(Layer layer, String instance_name)
    {
	super(layer, NAMESPACE, instance_name);
	
	// Set the default delimeter and wildcard
	tok_delimeter_ = ".";
	tok_wildcard_ = "*";
	
	// Create empty resource map
	resources_ = new TreeMap();
	// Create empty request queue
	requests_ = new TreeMap();
	
	//Get node name
	node_name = "" + instance_name;

	//Create an empty PeerInfo object
	peers = new PeerInfo();
    }
    
    //Returns an iterator over the names of all peers
    public Iterator getPeerNames(){
	return peers.peerNames();
    }
    
    //Returns an iterator over the network interfaces to all peers
    public Iterator getPeerNetIntfs(){
	return peers.peerNetIntfs();
    }
    
    public String getmyName(){
	return node_name;
    }

    //Implement NetIntfEvent interface method new_interface to keep track of each new peer
    public void new_interface(NetIntf intf){
	    //Add network interface to the PeerInfo object 
	    peers.addNetIntf(intf);
	    
	    //Manufacture a decomposed name
	    NSpaceChain decomp_name = new NSpaceChain();
	    
	    //Send handshake message
	    decomp_name.add(new NSpaceElem(new StringComponent("name")));
	    send_direct_via(intf, decomp_name, Service.default_context, new DemoAppData(node_name),ForwardHeaderType.APP_REQUEST);
	}

    //Implement NetIntfEvent interface method service_interface to keep track of each new peer
    public void service_interface(Service service, NetIntf intf){
	if (service.equals(this)) {
	    //Add network interface to the PeerInfo object
	    peers.addNetIntf(intf);

	    // Manufacture a decomposed name
	    NSpaceChain decomp_name = new NSpaceChain();
	    
	    //Send handshake message
	    decomp_name.add(new NSpaceElem(new StringComponent("name")));
	    send_direct_via(intf, decomp_name, Service.default_context, new DemoAppData(node_name),ForwardHeaderType.APP_REQUEST);
	}		
    }


  /// Add resources from DemoProperties
  public boolean addResources(Component gui_parent)
  {
    boolean		retval = true;
    String		resources = DemoProperties.getStringProperty(DemoProperties.DEMOSERVICE_RESOURCES);

    // No interfaces to build? Ok...
    if (resources == null) {
      // System.out.println("no " + DemoProperties.DEMOSERVICE_RESOURCES + " property.");
      return retval;
    }

    StringTokenizer	res_names = new StringTokenizer(resources);

    // Property name but no name list? Ok...
    if (res_names.countTokens() == 0) {
      if (gui_parent != null) {
	JOptionPane.showMessageDialog(gui_parent, DemoProperties.DEMOSERVICE_RESOURCES + " property is empty.",
				      "DemoService Add Resources", JOptionPane.INFORMATION_MESSAGE);
      } else {
	System.out.println("Empty " + DemoProperties.DEMOSERVICE_RESOURCES + " name list.");
      }

      return retval;
    }

    while (res_names.hasMoreTokens()) {
      String		res_prop = DemoProperties.DEMOSERVICE_RES + "." + res_names.nextToken();
      String		res_name = DemoProperties.getStringProperty(res_prop);

      // System.out.println("res_name = " + res_name);

      if (res_name != null) {
	NSpaceChain	decomp_name = null;

	try {
	  MsgLogger	logger = logger();

	  decomp_name = decompose(res_name);
	  addResource(decomp_name);
	  if (logger != null)
	    logger.logmsg("Added resource " + serialize(decomp_name) + " to local collection.");
	}

	catch (no_wildcard exc) {
	  String	msg =  "Wildcards not permitted in resource names";

	  if (gui_parent != null) {
	    JOptionPane.showMessageDialog(gui_parent, msg, "DemoService Add Resources", JOptionPane.ERROR_MESSAGE);
	  } else {
	    System.out.println(msg);
	  }
	}

	finally {
	  // decomp_name.delete();
	}
      } else {
	String		msg = "Missing resource name for " + res_name;

	if (gui_parent != null) {
	  JOptionPane.showMessageDialog(gui_parent, msg, "DemoService Add Resources", JOptionPane.INFORMATION_MESSAGE);
	} else
	  System.out.println(msg);
      }
    }

    return retval;
  }

  /// Add static routes from DemoProperties
  public boolean addStaticRoutes(Component gui_parent)
  {
    boolean		retval = true;
    String		routes = DemoProperties.getStringProperty(DemoProperties.DEMOSERVICE_STATIC_ROUTES);
    MsgLogger		logger = logger();

    // No interfaces to build? Ok...
    if (routes == null) {
      // System.out.println("no " + DemoProperties.DEMOSERVICE_STATIC_ROUTES + " property.");
      return retval;
    }

    StringTokenizer	route_names = new StringTokenizer(routes);

    // Property name but no names? Ok...
    if (route_names.countTokens() == 0) {
      if (gui_parent != null) {
	JOptionPane.showMessageDialog(gui_parent, DemoProperties.DEMOSERVICE_STATIC_ROUTES + " property is empty.",
				      "DemoService Add Routes", JOptionPane.INFORMATION_MESSAGE);
      } else {
	System.out.println("Empty " + DemoProperties.DEMOSERVICE_STATIC_ROUTES + " property.");
      }

      return retval;
    }

    while (route_names.hasMoreTokens()) {
      String		route_prop = DemoProperties.DEMOSERVICE_STATIC_ROUTE + "." + route_names.nextToken();
      String		route_name = DemoProperties.getStringProperty(route_prop);

      // System.out.println("route_name = " + route_name);

      if (route_name != null) {
	Layer		layer = layer();
	NSpaceChain	decomp_name = decompose(route_name);
	String		status_msg, decomp_str;

	decomp_str = decomp_name.toString();
	status_msg = "Static route " + decomp_str;

	if (layer.insert_static(this, decomp_name, Service.default_context)) {
	  status_msg = status_msg + " inserted.";
	} else
	  status_msg = status_msg + " not inserted.";

	if (logger != null)
	  logger.logmsg(status_msg);

	// No longer needed by this code, allow Java GC to reap it
	// decomp_name.delete();
      } else {
	String		msg = "Missing static route " + route_prop;

	if (gui_parent != null) {
	  JOptionPane.showMessageDialog(gui_parent, msg, "DemoService Add Routes", JOptionPane.INFORMATION_MESSAGE);
	} else
	  System.out.println(msg);
      }
    }

    return retval;
  }

  /// Add the aliases
  /**
   * This method is similar to addStaticRoutes(), except Alias routing
   * customization protocol notes are added instead of static resource
   * names and prefixes.
   */

  public boolean addResourceAliases(Component gui_parent)
  {
    boolean		retval = true;
    String		aliases = DemoProperties.getStringProperty(DemoProperties.DEMOSERVICE_ALIASES);
    MsgLogger		logger = logger();

    // No interfaces to build? Ok...
    if (aliases == null) {
      // System.out.println("no " + DemoProperties.DEMOSERVICE_ALIASES + " property.");
      return retval;
    }

    StringTokenizer	alias_names = new StringTokenizer(aliases);

    // Property name but no names? Ok...
    if (alias_names.countTokens() == 0) {
      String		msg = "Empty " + DemoProperties.DEMOSERVICE_ALIASES + " property.";

      if (gui_parent != null) {
	JOptionPane.showMessageDialog(gui_parent, msg, "DemoService Add Aliases", JOptionPane.INFORMATION_MESSAGE);
      } else {
	System.out.println(msg);
      }

      return retval;
    }

    while (alias_names.hasMoreTokens()) {
      String		alias_prop = DemoProperties.DEMOSERVICE_ALIAS + "." + alias_names.nextToken();
      String		alias_spec = DemoProperties.getStringProperty(alias_prop);

      // System.out.println("alias_prop = " + alias_prop);
      // System.out.println("alias_spec = " + alias_spec);

      if (alias_spec != null) {
	StringTokenizer	alias_toks = new StringTokenizer(alias_spec);

	if (alias_toks.countTokens() != 2) {
	  String	msg;

	  msg = "Invalid alias specification: " + alias_spec;

	  if (gui_parent != null) {
	    JOptionPane.showMessageDialog(gui_parent, msg, "Error", JOptionPane.ERROR_MESSAGE);
	  } else {
	    System.out.println(msg);
	  }
	} else {
	  String	alias_original = alias_toks.nextToken();
	  String	alias_mapsto = alias_toks.nextToken();
	  Layer		layer = layer();
	  NSpaceChain	decomp_original = decompose(alias_original);
	  NSpaceChain	decomp_mapsto = decompose(alias_mapsto);

	  if (AliasProtoCustom.insert_alias(layer, this, decomp_original, Service.default_context, decomp_mapsto,
					    Service.default_context)) {
	    if (logger != null)
	      logger.logmsg(decomp_original + " aliased to " + decomp_mapsto + " when forwarding.");
	  } else {
	    if (logger != null)
	      logger.logmsg("Alias from " + decomp_original + " to " + decomp_mapsto + " not inserted.");
	  }

	  // Allow Java GC to reap the objects
	  // decomp_original.delete();
	  // decomp_mapsto.delete();
	}
      }
    }

    return retval;
  }

  /// Add the load factors
  /**
   * This method is similar to addStaticRoutes(), except LFactor
   * routing customization protocol notes are added instead of static
   * resource names and prefixes.
   */

  public boolean addLoadFactors(Component gui_parent)
  {
    boolean		retval = true;
    String		prop_list = DemoProperties.getStringProperty(DemoProperties.DEMOSERVICE_LOAD_FACTORS);
    MsgLogger		logger = logger();

    // No interfaces to build? Ok...
    if (prop_list == null) {
      // System.out.println("no " + DemoProperties.DEMOSERVICE_ALIASES + " property.");
      return retval;
    }

    StringTokenizer	spec_list = new StringTokenizer(prop_list);

    // Property name but no names? Ok...
    if (spec_list.countTokens() == 0) {
      String		msg = "Empty " + DemoProperties.DEMOSERVICE_LOAD_FACTORS + " property.";

      if (gui_parent != null) {
	JOptionPane.showMessageDialog(gui_parent, msg, "DemoService Add Load Factors", JOptionPane.INFORMATION_MESSAGE);
      } else {
	System.out.println(msg);
      }

      return retval;
    }

    while (spec_list.hasMoreTokens()) {
      String		prop = DemoProperties.DEMOSERVICE_LOAD_FACTOR + "." + spec_list.nextToken();
      String		spec = DemoProperties.getStringProperty(prop);

      // System.out.println("wfactor prop = " + prop);
      // System.out.println("wfactor spec = " + spec);

      if (spec != null) {
	StringTokenizer	toks = new StringTokenizer(spec);

	if (toks.countTokens() != 2) {
	  String	msg;

	  msg = "Invalid load factor specification: " + spec;

	  if (gui_parent != null) {
	    JOptionPane.showMessageDialog(gui_parent, msg, "Error", JOptionPane.ERROR_MESSAGE);
	  } else {
	    System.out.println(msg);
	  }
	} else {
	  try {
	    Layer		layer = layer();
	    NSpaceChain		decomp_name;
	    double		lfactor;
	    WFactorProtoNote	wf_note;

	    decomp_name = decompose(toks.nextToken());
	    lfactor = Double.parseDouble(toks.nextToken());

	    if (LFactorProtoCustom.add_load_factor(layer, this, decomp_name, Service.default_context, lfactor)) {
	      if (logger != null)
		logger.logmsg("Load factor " + lfactor + " associated with " + decomp_name);
	    } else {
	      if (logger != null)
		logger.logmsg("FAILED: Load factor " + lfactor + " for name " + decomp_name);
	    }

	    // decomp_name.delete();
	  }

	  catch (NumberFormatException num_exc) {
	    String		msg = "Load factor constant should be a valid double precision value";

	    if (gui_parent != null) {
	      JOptionPane.showMessageDialog(gui_parent, msg, "Error", JOptionPane.ERROR_MESSAGE);
	    } else {
	      System.out.println(msg);
	    }
	  }

	  catch (Exception generic_exc) {
	    String		msg;

	    msg = "Caught exception processing load factor spec " + prop + "\n" + generic_exc;

	    if (gui_parent != null) {
	      JOptionPane.showMessageDialog(gui_parent, msg, "Error", JOptionPane.ERROR_MESSAGE);
	    } else {
	      System.out.println(msg);
	    }
	  }
	}
      }
    }

    return retval;
  }

  /// Add the reforwarder directives
  /**
   * This method is similar to addStaticRoutes(), except Reforward
   * notes are added instead of static resource names and prefixes.
   */

  public boolean addReforwarders(Component gui_parent)
  {
    boolean		retval = true;
    String		prop_list = DemoProperties.getStringProperty(DemoProperties.DEMOSERVICE_REFORWARDERS);
    MsgLogger		logger = logger();

    if (prop_list == null) {
      // System.out.println("no " + DemoProperties.DEMOSERVICE_REFORWARDERS + " property.");
      return retval;
    }

    StringTokenizer	spec_list = new StringTokenizer(prop_list);

    // Property name but no names? Ok...
    if (spec_list.countTokens() == 0) {
      String		msg = "Empty " + DemoProperties.DEMOSERVICE_REFORWARDERS + " property.";

      if (gui_parent != null) {
	JOptionPane.showMessageDialog(gui_parent, msg, "DemoService Add Reforwarders", JOptionPane.INFORMATION_MESSAGE);
      } else {
	System.out.println(msg);
      }

      return retval;
    }

    while (spec_list.hasMoreTokens()) {
      String		prop = DemoProperties.DEMOSERVICE_REFORWARD + "." + spec_list.nextToken();
      String		spec = DemoProperties.getStringProperty(prop);

      if (spec != null) {
	StringTokenizer	toks = new StringTokenizer(spec);

	if (toks.countTokens() != 2) {
	  String	msg;

	  msg = "Invalid reforward specification: " + spec;

	  if (gui_parent != null) {
	    JOptionPane.showMessageDialog(gui_parent, msg, "Error", JOptionPane.ERROR_MESSAGE);
	  } else {
	    System.out.println(msg);
	  }
	} else {
	  try {
	    Layer		layer = layer();
	    NSpaceChain		decomp_name;
	    String		directive_name;

	    decomp_name = decompose(toks.nextToken());
	    directive_name = toks.nextToken();

	    if (ReforwardForwBehavior.add_directive(layer, this, decomp_name, Service.default_context, directive_name)) {
	      if (logger != null)
		logger.logmsg("Reforward requests using " + directive_name + " for " + decomp_name);
	    } else {
	      if (logger != null)
		logger.logmsg("FAILED: Reforwarder using " + directive_name + " not installed for name " + decomp_name);
	    }

	    // decomp_name.delete();
	  }

	  catch (NumberFormatException num_exc) {
	    String		msg = "Load factor constant should be a valid double precision value";

	    if (gui_parent != null) {
	      JOptionPane.showMessageDialog(gui_parent, msg, "Error", JOptionPane.ERROR_MESSAGE);
	    } else {
	      System.out.println(msg);
	    }
	  }

	  catch (Exception generic_exc) {
	    String		msg;

	    msg = "Caught exception processing load factor spec " + prop + "\n" + generic_exc;

	    if (gui_parent != null) {
	      JOptionPane.showMessageDialog(gui_parent, msg, "Error", JOptionPane.ERROR_MESSAGE);
	    } else {
	      System.out.println(msg);
	    }
	  }
	}
      }
    }

    return retval;
  }

  /// Name decomposition function
  /**
   * This method must be provided by the Service-derived
   * object. However, as is the case for DemoService, it's easier to
   * convert the name to a string and then decompose the string.
   */

  public NSpaceChain decompose(name_representation name)
    throws ClassCastException
  {
    try {
      return decompose(((StringComponent) name).toString());
    }

    catch (ClassCastException exc) {
      System.out.println("Could not convert name (name_representation) to String type.");
      System.out.println("Name was " + name);
      throw exc;
    }
  }

  /// The String-based name composition function.
  public NSpaceChain decompose(String name)
  {
    NSpaceChain		decomp_name;
    StringTokenizer	stok;

    decomp_name = new NSpaceChain();
    stok = new StringTokenizer(name, tok_delimeter_);

    while (stok.hasMoreTokens()) {
      String		tok;
      NSpaceElem	component;

      tok = stok.nextToken();
      if (tok.compareTo(tok_wildcard_) == 0) {
	component = new NSpaceElem(NSpaceElem.DEFAULT_WILDCARD_COLOR);
      } else {
	component = new NSpaceElem(new StringComponent(tok));
      }

      decomp_name.add(component);
    }

    // System.out.println("decomp_name = " + decomp_name);

    return decomp_name;
  }

  /// Name serialization method
  /**
   * @param ofeed The Java proxy object for an output I/O feed
   * @param decom_name The decomposed name, coming from C++
   */
  public void serialize(OutputAdaptor ostream, NSpaceChain decomp_name)
  {
    NSpaceElem		comp;
    counter_token_t	n_comps;

    // Put a counter marker in the output frame stream to track
    // the number of components written:

    n_comps = ostream.begin_counter();

    // Get the C++ head of the decomposed name's NSpaceElem list
    comp = decomp_name.head();

    // While the C++ pointer isn't NULL...
    while (comp != null) {
      if (comp.is_wildcard()) {
	// Output wildcard and wildcard "color"
	ostream.write_string(tok_wildcard_);
	ostream.write_int(comp.wildcard_color());
      } else
	ostream.write_string(((StringComponent) comp.component()).toString());

      // Increment the counter marker
      n_comps.incr();

      // Pad to 2^1 alignment in output frame
      ostream.pad_align(1);

      // Get the parent name component
      comp = comp.parent();
    }

    // We've written everything out, so finalize the counter
    ostream.end_counter(n_comps);
  }

  /// Name serialization method (2)
  /**
   * @param decom_name The decomposed name, coming from C++
   *
   * This method outputs a String version of the decomposed name that
   * decompose() [vide supra] will handle.
   */
  public String serialize(NSpaceChain decomp_name)
  {
    NSpaceElem		comp;
    StringBuffer	result = new StringBuffer();

    // Get the C++ head of the decomposed name's NSpaceElem list
    comp = decomp_name.tail();

    // While the C++ pointer isn't NULL...
    while (comp != null) {
      if (comp.is_wildcard()) {
      	// Append the wildcard delimeter
	// Note: Only the default wildcard color is supported.

	result.append(tok_wildcard_);
      } else {
	// Here's a righteous kludge: We know that we stored Java-paired
	// objects into the underlying C++ framework initially, however, ALL of
	// the type information gets lost when FLAPPS cooks up a C++
	// NSpaceChain for the routing protocol update. NSpaceElem does have
	// a method called component() that attempts to convert the stored
	// component to the C++ ShadowName_representation type, which is paired
	// with a Java object.

	result.append(((StringComponent) comp.component()).toString());
      }

      // Get the parent name component
      comp = comp.child();

      if (comp != null)
      	result.append(tok_delimeter_);
    }

    return result.toString();
  }

  /// Name unserialization method
  public NSpaceChain unserialize(InputAdaptor istream)
  {
    NSpaceChain		retval;
    long		n_comps = istream.read_counter();

    retval = new NSpaceChain();

    while (n_comps > 0) {
      String		comp;

      comp = istream.read_string();
      if (comp.equals(tok_wildcard_)) {
	int		color;

	color = istream.read_int();
	retval.push(new NSpaceElem(color));
      } else {
	retval.push(new NSpaceElem(new StringComponent(comp)));
      }

      istream.eat_align(1);
      --n_comps;
    }

    return retval;
  }
    //Method to broadcast DefCOM victim IP
    void broadcastAlarm(long victimIP){
	//Let kernel know of victim's IP address
	kernel_comm.set_victim_and_rl(victimIP,10000);		  
	//Setup broadcast
	UseDirective.setDirective(UseDirective.BROADCAST);
	Iterator it = getPeerNames();	
	while(it.hasNext()){
	    try{
		send_request((String)it.next(),"ALARM victimIP="+victimIP);
	    }
	    catch(forward_exception fe){
		System.out.println("Cannot broadcast ALARM message: "+fe);
	    }
	    catch(missing_forw_behavior mfb){
		System.out.println("Cannot broadcast ALARM message: "+mfb);
	    }
	}
	//reset to default directive
	UseDirective.setDirective(UseDirective.DEFAULT_DIRECTIVE);
    }


  //------------------------------------------------------------------------
  /// Request sending method
  /**
   * This method is synthetic to DemoService, it is not specified by FLAPPS.
   *
   * @par
   *
   * This is where the application sends a request. First, the resource
   * name is decomposed. Then, a forwarding token is generated via the
   * Service's get_forwardtoken() method. The token's send_appdata() method
   * actually figures out which interfaces over which the request gets sent
   * and calls the interface's send_appdata() method on our behalf.
   *
   * @par
   *
   * Should probably make sure that the token isn't null, but it should
   * be sufficient to catch the exception that'll get raised instead.
   */

  public void send_request(String res_name, String msg)
    throws forward_exception, missing_forw_behavior
  {
    synchronized (FInterlock.lockobj) {
      NSpaceChain		decomp_name = null;
      ForwDirective		directive = null;
      ForwardToken		forw_token = null;

      try {
	// Decompose the resource name
	decomp_name = decompose(res_name);

	// Create the DemoAppData request
	DemoAppData		request = new DemoAppData(msg);

	// Get the currently active forwarding directive
	directive = UseDirective.directive(Service.default_context);

	// Grab the FLAPPS global lock
	synchronized (FInterlock.lockobj) {
	  // See if the request can be forwarded:

	  forw_token = get_forwardtoken(decomp_name, Service.default_context, directive);
	  if (forw_token != null) {
	    // Yes, it can... so ask forwarding token to send the
	    // request to the adjacent next-hop peers:

	    forw_token.send_appdata(this, request, ForwardHeaderType.APP_REQUEST);

	    // Add the request to the service's outstanding request map,
	    // expecting a reply in the future. Local outstanding requests and
	    // remote outstanding requests are disambiguated by a null
	    // vs. non-null forwarding token.

	    DemoReqId		req_id;
      
	    req_id = request.getRequestId();
	    requests_.put(req_id, new OutstandingRequest(request, null));

	    /*
	      System.out.println("Sent request ID:");
	      HexDump.dump(System.out, req_id.getByteArray());
	    */
	  }
	}
      }

      catch (null_service_object svc_exc) {
	System.out.println("Caught unexpected null_service_object exception.");
      }

      catch (null_appdata_object appdata_exc) {
	System.out.println("Caught unexpected null_appdata_object exception.");
      }

      finally {
	if (decomp_name != null) {
	  // decomp_name.delete();
	}

	if (directive != null) {
	  // directive.delete();
	}

	if (forw_token != null) {
	  // forw_token.delete();
	}
      }
    }
  }

  //------------------------------------------------------------------------
  /// Request receiver method

  public synchronized void recv_request(ForwardToken in_token, app_data_tag request)
  {
    DemoAppData		app_data = (DemoAppData) request;
    MsgLogger		logger = logger();

    if (logger != null) {
      StringBuffer	msg = new StringBuffer();

      // in_token.dump(logger, 0);
      System.out.println("-- in_token = " + in_token.toString());

      msg.append("DemoAppData payload: '");
      msg.append(app_data.getMessage());
      msg.append("'");

      logger.continue_line(msg.toString());
    }

    ServiceResource	res;
    NSpaceChain		decomp_name = in_token.decomposed_name();
    
    //Check for handshake message
    if(((StringComponent)decomp_name.tail().component()).toString().equals("name")){
	peers.addName(app_data.getMessage());
    }
    //Check for stamp exchange message
    else if(((StringComponent)decomp_name.tail().component()).toString().equals("timestamp")){
	try{
	    StringTokenizer tok = new StringTokenizer(app_data.getMessage());
	    if(tok.countTokens() != 3){
		System.out.println("Invalid stamp message received" + app_data.getMessage());
		return;
	    }
	    String peer = tok.nextToken();
	    if(peers.containsName(peer)){	    
		int stamp1 = new Integer(tok.nextToken()).intValue();
		int stamp2 = new Integer(tok.nextToken()).intValue();
		System.out.println("Received stamp from peer:" + peer + "Stamps: " + stamp1 +","+ stamp2);
		StampingThread.stamps_from_peer(peer,stamp1,stamp2);
	    }
	    else
		System.out.println("Stamp received from unknown peer: " + peer);
	}
	catch(NoSuchElementException e){
	    System.out.println("Incomplete stamp message: " + e);
	}
	catch(NumberFormatException e){
	    System.out.println("Stamp message format incorrect: " + e);
	}
    }
    else{
	res = lookupResource(decomp_name);
	if (res != null) {
	    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	    // Request's resource name belongs to the local peer's collection
	    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	    
	    if (logger != null) {
		logger.continue_line("Resource belongs to local peer, sending reply.");
	    }
	    //Check for incoming ALARM message and re-broadcast
	    StringTokenizer tok = new StringTokenizer(app_data.getMessage());
	    if(tok.countTokens() == 2){
		if(tok.nextToken().equals("ALARM")){
		    System.out.println("Received ALARM message");
		    StringTokenizer tok2 = new StringTokenizer(tok.nextToken(),"=");
		    if((tok2.countTokens() != 2)||(!(tok2.nextToken().equals("victimIP")))){
			System.out.println("Invalid alarm message received" + app_data.getMessage());
		    }
		    else{//Set victim IP in kernel
			try{
			    System.out.println("Setting ALARM VICTIM!!");
			    kernel_comm.set_victim_and_rl(new Long(tok2.nextToken()).longValue(),10000);
			}
			catch(NumberFormatException e){
			    System.out.println("Error in alarm message received, invalid victimIP: "+ app_data.getMessage());			
			}
			//Perform re-broadcast
			System.out.println("Re-broadcasting ALARM message");
			UseDirective.setDirective(UseDirective.BROADCAST);
			ForwDirective directive = UseDirective.directive(Service.default_context);
			NSpaceChain decomp_peer_name = null;
			ForwardToken	forw_token = null;
			Iterator it = getPeerNames();
	    
			while(it.hasNext()){
			    decomp_peer_name = decompose((String) it.next());
			    forw_token = reforward(decomp_peer_name, in_token, Service.default_context, directive);
			    try{
				forw_token.send_appdata(this, app_data, ForwardHeaderType.APP_REQUEST);
			    }
			    catch (null_service_object svc_exc) {
				System.out.println("Caught unexpected null_service_object exception. Could not broadcast ALARM.");
			    }
			    
			    catch (null_appdata_object appdata_exc) {
				System.out.println("Caught unexpected null_appdata_object exception. Could not broadcast ALARM");
			    }
			    
			}
			//reset to default directive
			UseDirective.setDirective(UseDirective.DEFAULT_DIRECTIVE);
    
		    }
		}		   
	    }
	
	    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	    // Clone the input (recv-side) token, convert it to a reply token:
	    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	    
	    ForwardToken	reply_token = in_token.clone_self();
	    
	    reply_token.reply_token(in_token);
	    
	    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	    // Set the DemoAppData reply flag
	    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	    
	    app_data.setReplyFlag();
	    
	    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	    // Send the reply to original sender
	    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	    
	    try {
		reply_token.send_appdata(this, app_data, ForwardHeaderType.REPLY_HEADER);
		
		/*
		  DemoReqId		req_id = app_data.getRequestId();
		  
		  System.out.println("Sent reply for request ID:");
		  HexDump.dump(System.out, req_id.getByteArray());
		*/
	    }
	    
	    catch (null_service_object svc_exc) {
		System.out.println("Caught unexpected null_service_object exception.");
	    }
	    
	    catch (null_appdata_object appdata_exc) {
		System.out.println("Caught unexpected null_appdata_object exception.");
	    }
	    
	    finally {
		// Don't need reply token at this point, so arrange to release C++
		// allocated memory, allowing Java to GC the object
		
		// reply_token.delete();
	    }
	} else {
	    ForwardToken	forw_token = null;
	    ForwDirective	directive = null;
	    
	    try {
		//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
		// Reforward a resource that isn't the local peer's. This 
		//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
		
		directive = UseDirective.directive(Service.default_context);
		forw_token = reforward(decomp_name, in_token, Service.default_context, directive);
		forw_token.send_appdata(this, app_data, ForwardHeaderType.APP_REQUEST);
		
		if (logger != null) {
		    logger.continue_line("Not a local peer resource, reforwarding");
		}
		
		//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
		// Put reforwarded request into the requests_ map for later reply,
		// creating the reply forwarding token to prevent later work.
		//
		// N.B.: The DemoAppData request ID is generated during
		// forw_token.send_appdata(). Otherwise, it will be invariant null.
		//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
		
		ForwardToken		reply_forwtoken = in_token.clone_self();
		XApplicationForwToken	reply_token = (XApplicationForwToken) reply_forwtoken;
		DemoReqId		req_id = app_data.getRequestId();
		
		reply_token.reply_token(in_token);
		requests_.put(app_data.getRequestId(), new OutstandingRequest(app_data, reply_token));
		
		/*
		  System.out.println("Stored request ID:");
		  HexDump.dump(System.out, req_id.getByteArray());
		*/
	    }
	    
	    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	    // Got a forward_exception: Send error data back to sender
	    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	    
	    catch (forward_exception forw_exc) {
		int	current_directive = UseDirective.getDirective();
		
		// Handle broadcast special case:
		if (current_directive != UseDirective.BROADCAST || forw_exc.reasonCode() != forward_exception.FORWARD_PREVENTED) {
		    if (logger != null) {
			logger.continue_line("Forwarding exception: " + forw_exc);
			logger.continue_line("Error data message sent.");
		    }
		    
		    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
		    // Clone the receive token, turn it around as a reply token:
		    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
		    
		    ForwardToken		err_token = in_token.clone_self();
		    
		    err_token.reply_token(in_token);
		    
		    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
		    // Send the error message back:
		    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
		    
		    DemoErrorData	err_data = new DemoErrorData(forw_exc.reasonCode(), app_data.getRequestId());
		    
		    try {
			err_token.send_appdata(this, err_data, ForwardHeaderType.ERROR_HEADER);
		    }
		    
		    catch (null_service_object svc_exc) {
			System.out.println("Caught unexpected null_service_object exception.");
		    }
		    
		    catch (null_appdata_object appdata_exc) {
			System.out.println("Caught unexpected null_appdata_object exception.");
		    }
		    
		    finally {
			// err_token.delete();
		    }
		} else if (current_directive == UseDirective.BROADCAST && logger != null) {
		    logger.continue_line("Broadcast not relayed, empty next-hop peer set.");
		}
	    }
	    
	    catch (Throwable java_exc) {
		if (logger != null) {
		    logger.continue_line("Failed to reforward request: " + java_exc);
		}
	    }
	    
	    finally {
		// Reclaim C++ memory and allow Java to GC forw_token:
		if (forw_token != null)
		    // forw_token.delete();
		    
		    // Reclaim directive's C++ memory too:
		    if (directive != null) {
			// directive.delete();
		    }
	    }
	}
    }
  }

  //------------------------------------------------------------------------
  /// Reply receiver method
  public synchronized void recv_reply(ForwardToken in_token, app_data_tag app_data)
  {
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    // Got a reply back from someone: is it a local request or remote
    // request?
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    DemoAppData		request = (DemoAppData) app_data;
    DemoReqId		req_id = request.getRequestId();
    MsgLogger		logger = logger();

    /*
    System.out.println("Reply request ID:");
    HexDump.dump(System.out, req_id.getByteArray());
    */

    OutstandingRequest	outstanding = (OutstandingRequest) requests_.get(req_id);

    if (outstanding != null) {
      DemoAppData		reply_data = outstanding.getRequest();
      XApplicationForwToken	reply_token = outstanding.getReplyToken();

      if (reply_token == null) {
	//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	// Reply was sent for a local request
	//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	if (logger != null) {
	  logger.logmsg("Reply received for locally originated request");
	  logger.continue_line("DemoAppData payload: '" + reply_data.getMessage() + "'");
	}

	requests_.remove(request.getRequestId());
      } else {
	if (logger != null) {
	  logger.logmsg("Reply received for remotely originated request, sending reply");
	}

	//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	// Set the DemoAppData reply flag
	//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	reply_data.setReplyFlag();

	//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	// Send the reply to original sender
	//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	try {
	  reply_token.send_appdata(this, reply_data, ForwardHeaderType.REPLY_HEADER);


	  //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	  // Remove request from the outstanding request queue
	  //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	  requests_.remove(req_id);
	}

	catch (null_service_object svc_exc) {
	  System.out.println("Caught unexpected null_service_object exception.");
	  requests_.remove(req_id);
	}

	catch (null_appdata_object appdata_exc) {
	  System.out.println("Caught unexpected null_appdata_object exception.");
	  requests_.remove(req_id);
	}

	finally {
	  // Reclaim C++ memory and allow Java to GC reply_token:
	  // reply_token.delete();
	}
      }
    } else {
      if (logger != null) {
	logger.logmsg("Reply received, but not found in oustanding request map.");
      }
    }
  }

  //------------------------------------------------------------------------
  /// FLAPPS error receiver method

  public synchronized void recv_error(ForwardToken in_token, app_data_tag err_data)
  {
    DemoErrorData		derr_data = (DemoErrorData) err_data;
    DemoReqId			req_id = derr_data.getRequestId();
    OutstandingRequest		out_req;
    MsgLogger			logger = logger();

    out_req = (OutstandingRequest) requests_.get(req_id);
    if (out_req != null) {
      // Remove from requests_ map
      requests_.remove(req_id);

      ForwardToken		err_token = out_req.getReplyToken();

      if (err_token == null) {
	//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	// locally originated request, and we got the error:
	//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	if (logger != null) {
	  String		res_name = serialize(in_token.decomposed_name());

	  logger.logmsg("Error reply received for request for " + res_name + ": ");
	  logger.continue_line("-- " + derr_data.reasonString());
	}
      } else {
	//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	// remotely originated request, propagate the error message
	//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

	try {
	  err_token.send_appdata(this, derr_data, ForwardHeaderType.ERROR_HEADER);

	  if (logger != null) {
	    String		res_name = serialize(in_token.decomposed_name());

	    logger.logmsg("Error reply received for request for " + res_name + ": ");
	    logger.continue_line("-- " + derr_data.reasonString());
	    logger.continue_line("-- Returning to sender.");
	  }
	}

	catch (null_service_object svc_exc) {
	  String	msg = "DemoService.recv_error caught unexpected null_service_object exception";

	  if (logger != null) {
	    logger.logmsg(msg);
	  } else {
	    System.out.println(msg);
	  }
	}

	catch (null_appdata_object appdata_exc) {
	  String	msg = "DemoService.recv_error caught unexpected null_appdata_object exception";

	  if (logger != null) {
	    logger.logmsg(msg);
	  } else {
	    System.out.println(msg);
	  }
	}

	finally {
	  // Reclaim C++ memory, allow Java to GC err_token:
	  // err_token.delete();
	}
      }
    } else {
      if (logger != null) {
	String		res_name = serialize(in_token.decomposed_name());
	  
	logger.logmsg("Error reply received for request for " + res_name + ": ");
	logger.continue_line("-- " + derr_data.reasonString());
	logger.continue_line("-- Unable to return to sender.");
      }
    }
  }

  //------------------------------------------------------------------------
  /// Add decomposed resource names to the resource set
  public synchronized void addResource(NSpaceChain decomp_name)
    throws no_wildcard
  {
    NSpaceElem		elem;
    ServiceResource	res;

    // First pass through: Look for wildcards
    elem = decomp_name.tail();
    while (elem != null) {

      if (elem.is_wildcard()) {
	throw new no_wildcard();
      }

      elem = elem.child();
    }

    // Second pass: Add to cascading tree maps:

    elem = decomp_name.tail();
    res = null;

    while (elem != null) {
      String		key;

      key = ((StringComponent) elem.component()).toString();
      if (res != null) {
	res = res.addResource(key);
      } else {
	if (!resources_.containsKey(key)) {
	  res = new ServiceResource();
	  resources_.put(key, res);
	} else {
	  res = (ServiceResource) resources_.get(key);
	}
      }

      elem = elem.child();
    }
  }

  /// Lookup a decomposed name, see if it's in the resource set
  /**
   * @returns null if decomposed name is in the resource set, otherwise
   * the ServiceResource object corresponding to the last name component.
   */
  public ServiceResource lookupResource(NSpaceChain decomp_name)
  {
    NSpaceElem		elem;
    ServiceResource	res;

    elem = decomp_name.tail();
    res = null;

    while (elem != null) {
      String		key;

      key = ((StringComponent) elem.component()).toString();

      // Precondition: res == null -> lookup in resources_,
      //               res != null -> lookup in ServiceResource's children_
      // res == null only on the first time through the loop.

      if (res != null) {
	res = res.lookupResource(key);
      } else {
	if (resources_.containsKey(key)) {
	  res = (ServiceResource) resources_.get(key);
	}
      }

      // Postcondition: res == null happens iff key not in the associated
      // TreeMap (either resources_ or ServiceResource's children_)

      if (res == null)
	return null;

      elem = elem.child();
    }

    // If the resource has children, the loop above only did a partial
    // match.

    if (res.hasChildren())
      return null;
    else
      return res;
  }

  /// Set the tokenizer's delimeter
  /**
   * @note
   *
   * This delimeter is used by StringTokenizer, so there can be
   * multiple delimeters. However, StringTokenizer will elide multiple
   * delimeters together, as is the default.
   */
  public void setDelimeter(String delim)
  {
    tok_delimeter_ = delim;
  }

  /// Set the name decomposer's wildcard character
  public void setWildcard(String wildcard)
  {
    tok_wildcard_ = wildcard;
  }

  /// Get the current delimeter
  public String getDelimeter()
  {
    return tok_delimeter_;
  }

  /// Get the current wildcard
  public String getWildcard()
  {
    return tok_wildcard_;
  }
}

//----------------------------------------------------------------------
/// DemoService resources
/**
 * @ingroup jni_impl
 */

class ServiceResource
{
  /// Subsidiary resource tree
  TreeMap		children_;

  /// Default constructor
  public ServiceResource()
  {
    children_ = new TreeMap();
  }

  /// Add a resource to our set
  public ServiceResource addResource(String key)
  {
    ServiceResource	retval;

    if (!children_.containsKey(key)) {
      retval = new ServiceResource();
      children_.put(key, retval);
    } else {
      retval = (ServiceResource) children_.get(key);
    }

    return retval;
  }

  /// Remove a resource from our set
  public boolean removeResource(String key)
  {
    // Not implemented yet.
    return true;
  }

  /// Lookup remainder of NSpaceChain, determine if resource is in our set
  public ServiceResource lookupResource(String key)
  {
    if (children_.containsKey(key))
      return (ServiceResource) children_.get(key);
    else
      return null;
  }

  /// Does the node have children?
  public boolean hasChildren()
  {
    if (children_.size() > 0)
      return true;
    else
      return false;
  }
}

//--------------------------------------------------------------------------
/// Outstanding request container
/**
 * @ingroup jni_impl
 *
 * This class is a container for holding on to the forwarding token
 * and the application data originally sent.
 */

class OutstandingRequest
{
  /// The request
  DemoAppData		request_;

  /// The reply forwarding token
  XApplicationForwToken	reply_token_;

  /// Default constructor
  public OutstandingRequest(DemoAppData req, XApplicationForwToken reply_token)
  {
    request_ = req;
    reply_token_ = reply_token;
  }

  /// Get the request
  public DemoAppData getRequest()
  {
    return request_;
  }

  /// Get the forwarding token
  public XApplicationForwToken getReplyToken()
  {
    return reply_token_;
  }
}
