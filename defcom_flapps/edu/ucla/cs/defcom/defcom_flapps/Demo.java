/*------------------------------------------------------------------------
 * Demo.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: Demo.java,v 1.4 2003/12/09 05:37:13 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/Demo.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  FLAPPS Demo application
 */

package edu.ucla.cs.defcom.defcom_flapps;

import java.io.UnsupportedEncodingException;
import java.io.FileNotFoundException;
import java.io.FileInputStream;
import java.io.IOException;

import java.net.UnknownHostException;

import java.util.StringTokenizer;
import java.lang.String;
import java.lang.Integer;
import java.io.File;
import java.io.RandomAccessFile;
import java.util.Iterator;

import java.awt.event.*;
import java.awt.*;
import javax.swing.*;

import org.aero.JFLAPPS.*;

import org.aero.JFLAPPS.Base.RouteManager;
import org.aero.JFLAPPS.Base.TopoManager;
import org.aero.JFLAPPS.Base.MsgLogger;

import org.aero.JFLAPPS.Inet.*;

import org.aero.JFLAPPS.Bundles.StaticTopoConBundle;
import org.aero.JFLAPPS.Bundles.InetPasvClusterTopoConBundle;
import org.aero.JFLAPPS.Bundles.RawDVRouteProtoBundle;
import org.aero.JFLAPPS.Bundles.RawIncrHopRouteProtoBundle;
import org.aero.JFLAPPS.Bundles.RawPathLatencyBundle;
import org.aero.JFLAPPS.Bundles.AliasBundle;
import org.aero.JFLAPPS.Bundles.LoadFactorBundle;
import org.aero.JFLAPPS.Bundles.LoadLatencyBundle;
import org.aero.JFLAPPS.Bundles.ReforwardBundle;

import edu.ucla.cs.defcom.defcom.*;
import edu.ucla.cs.defcom.stamping_thread.*;



/// The FLAPPS Demo application
/**
 * @ingroup jni_impl
 */

public class Demo
  extends FrameInetLayer
{
  /// Peer identifier
  /**
   * This is merely a number that identifies the peer when attempting
   * to discriminate between different peer's output or window frames.
   */
  int				peer_identifier_;
  /// Terminate flag
  boolean			terminate_;
  /// Message logging object
  MsgLogger			logger_;
  /// The demo service object
  DemoService			service_;
  /// Internet protocol network interface factory
  DemoInetNetIntfFactory	intf_factory_;
  /// The GUI object
  DemoGUI			gui_;

  /// The demo constructor
  public Demo(boolean with_gui, int peer_id)
    throws already_attached, UnsupportedEncodingException
  {
    // We're a subclass of Layer, which'll pull in the FLAPPS shared
    // libraries, but it's considered good form to call our super's ctor:

    super();

    /// Peer network/Topology construction manager
    TopoManager			topo_mgr_;
    /// FLAPPS routing protocol manager
    RouteManager		rt_mgr_;

    // Set peer identifiers
    peer_identifier_ = peer_id;

    // We're running, not terminated

    terminate_ = false;

    if (with_gui) {
      // Boot up the GUI and PaneLogger message logging object

      gui_ = new DemoGUI(this);
      logger_ = new PaneLogger(gui_.getMsgTextArea());
    } else {
      // Log messages to System.out instead
      gui_ = null;
      logger_ = new SystemOutLogger();
    }

    // Set the Layer's message logging object
    logger(logger_);

    // Pick up the global listen-only flag from the properties:

    Boolean			bvalue;

    bvalue = DemoProperties.getBooleanProperty(DemoProperties.DEMO_LISTEN_ONLY);
    if (bvalue != null)
      JLayer.listenOnly(bvalue.booleanValue());

    // Create the demo's service object, that sits atop the Layer

    String			instance_name;

    instance_name = DemoProperties.getStringProperty(DemoProperties.SERVICE_INSTANCE);
    if (instance_name == null || instance_name.equals(""))
      instance_name = "__DUMMY_SERVICE__";

    service_ = new DemoService(this, instance_name);
    service_.logger(logger_);
    service_.setDebug(DemoProperties.getLongOption(DemoProperties.SERVICE_DEBUG));

    // Create the DemoInetNetIntfFactory object (for StaticTopoCon and
    // PasvClusterTopoCon):

    intf_factory_ = new DemoInetNetIntfFactory();
    intf_factory_.setLogger(logger_);
    intf_factory_.setDefDebug(DemoProperties.getLongOption(DemoProperties.INETNETINTF_DEF_DEBUG));

    // Acquire the layer's topology construction manager, set
    // debugging verbosity

    topo_mgr_ = getTopoManager();
    topo_mgr_.logger(logger_);
    topo_mgr_.setDebug(DemoProperties.getLongOption(DemoProperties.TOPOMGR_DEBUG));

    // Acquire the layer's routing protocol manager, set debugging
    // verbosity

    rt_mgr_ = getRouteManager();
    rt_mgr_.logger(logger_);
    rt_mgr_.setDebug(DemoProperties.getLongOption(DemoProperties.RTMGR_DEBUG));

    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    // Static, point-to-point topology construction
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    StaticTopoConBundle.install(this, "__demo__", logger_, intf_factory_);

      NetIntfListener.addListener(service_);

    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    // Passive cluster topology construction
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    
  /*
    try {
      InetPasvClusterTopoConBundle.install(this, "__demoPasv__", InetPasvClusterTopoCon.DEF_TOPO_GROUP, logger_, intf_factory_,
					   service_);
    }

    catch (IOException exc) {
      System.out.println("-- Got java.io.IOException initializing InetPasvClusterTopoCon");
      System.out.println(exc);
      System.exit(1);
    }
   */

    // Got successfully constructed...

    /* 
    if (gui_ != null)
      pasvcluster_topo_.addInetNetIntfChangeListener(gui_);
     */

    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    // Set the layer's routing protocol manager's logger and spew level:
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    RouteManager		rt_mgr = getRouteManager();

    rt_mgr.logger(logger_);
    rt_mgr.setDebug(DemoProperties.getLongOption(DemoProperties.RTMGR_DEBUG));

    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    // Install routing protocols.
    //
    // Note that the order is somewhat important, since this is the order for
    // the default routing protocol precedences.
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    // Install the incremental-hop routing protocol
    //
    // This routing protocol is similar to the distance-vector routing
    // protocol but works incrementally (not periodically)
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    RawIncrHopRouteProtoBundle.install(this, logger_, DemoProperties.getLongOption(DemoProperties.INCRHOP_DEF_DEBUG));

    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    // Install the distance-vector routing protocol
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    RawDVRouteProtoBundle.install(this, logger_, DemoProperties.getLongOption(DemoProperties.DVPROTO_DEF_DEBUG));

    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    // Install the routing protocol customizations and their respective
    // forwarding behaviors:
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    // Install "reforward" forwarding behavior:
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    ReforwardBundle.install(this, logger_, DemoProperties.getLongOption(DemoProperties.REFORWARD_DEBUG));

    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    // Install the "alias" forwarding behavior:
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    AliasBundle.install(this, logger_, DemoProperties.getLongOption(DemoProperties.ALIASFORW_DEBUG));

    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    // Install the "load factor" forwarding behavior:
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    LoadFactorBundle.install(this, logger_, DemoProperties.getLongOption(DemoProperties.LFACTORFORW_DEBUG));

    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    // Install the path-latency routing protocol and forwarding behavior
    // bundle.
    //
    // NOTE: Path latency is actually two pieces, a routing protocol
    // that does measurements and the routing customization/forwarding
    // behavior. Thus, it's possible to see what the routing protocol
    // is exchanging between peers by setting the first debugging
    // flags. The second debugging flags control the forwarding
    // behavior's output.
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    RawPathLatencyBundle.install(this, logger_, DemoProperties.getLongOption(DemoProperties.PATHLATENCY_DEF_DEBUG),
				 DemoProperties.getLongOption(DemoProperties.PATHLATENCY_FORW_DEF_DEBUG));

    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    // Install the 'load x latency' forwarding behavior bundle
    //
    // NOTE: Load x latency is a pseudo routing protocol that listens for
    // changes to both load factor and path latency routing protocols. There
    // is no external formatter. This routing protocol is relatively light
    // weight.
    //++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    LoadLatencyBundle.install(this, logger_, DemoProperties.getLongOption(DemoProperties.LOADLATENCY_DEF_DEBUG),
		      	      DemoProperties.getLongOption(DemoProperties.LOADLATENCY_FORW_DEF_DEBUG));
  }

  /// Finalize method
  /**
   * Disassociate all of the member variables, attempt to run garbage
   * collection, see what bugs (if any) show up.
   */
  protected void finalize()
  {
    logger_ = null;
    service_ = null;
    intf_factory_ = null;
    // rt_mgr_ = null;
    gui_ = null;

    System.gc();
    System.runFinalization();
  }

  /// Get peer identifier
  public int getPeerIdentifier()
  {
    return peer_identifier_;
  }

  /// Set the termination flag
  public void setTerminate(boolean val)
  {
    synchronized(this) {
      terminate_ = val;
      notify();
    }
  }

  /// Get the service object
  /**
   * @todo
   * Might want to rethink how this is done. Would rather like to
   * enumerate all services registered with the current Layer object, but
   * right now this is only one service.
   */

  public DemoService getDemoService()
  {
    return service_;
  }

  /// Get the MsgLogger object
  public MsgLogger getLogger()
  {
    return logger_;
  }

  /// Get the InetNetIntfFactory object
  public DemoInetNetIntfFactory getNetIntfFactory()
  {
    return intf_factory_;
  }


  /// Main! CHANGE MADE BY VISHWA: 11/6/03
  public static void main(String[] args)
  {
    try {
      Demo		app;
      String		app_propfile = null;
      boolean		with_gui = false, gui_flag_set = true; //with_gui CHANGED from true, gui_flag_set changed from false
      int		argc = -1;
      int		total_runtime = 0;
      int		peer_identifier = 0;
      boolean		total_runtime_set = false;
      long              victim = -1;
      boolean           alarm = false;
      long               delay = 0;
      
      if (args.length == 0) {
	  with_gui = false;  //with_gui default value CHANGED from true
      } else {
	for (argc = 0; argc < args.length; /* empty */) {
	  if (args[argc].equals("-with-gui")) {
	    with_gui = true;
	    gui_flag_set = true;
	    ++argc;
	  }/* else if (args[argc].equals("-without-gui")) {
	    * with_gui = false;
	    * gui_flag_set = true;
	    * ++argc;
	    }*/ else if (args[argc].equals("-timeout")) {
	    try {
	      total_runtime = Integer.parseInt(args[argc+1]);
	      total_runtime *= 1000; // milliseconds...!
	      total_runtime_set = true;
	      argc += 2;
	    }

	    catch (NumberFormatException exc) {
	      // Forces usage message.
	      break;
	    }
	  } else if (args[argc].equals("-alarm")) {
	      StringTokenizer tok = new StringTokenizer(args[argc+1],".");
	      if(tok.countTokens() != 4){
		  System.out.println("Victim IP address invalid");
		  System.exit(1);
	      }
	      else{
		  victim = new Integer(tok.nextToken()).intValue() << 24;
		  victim += new Integer(tok.nextToken()).intValue() << 16;
		  victim += new Integer(tok.nextToken()).intValue() << 8;
		  victim += new Integer(tok.nextToken()).intValue();		  
		  alarm = true;
		 
		  try{
		      delay = new Long(args[argc+2]).longValue();
		  }
		  catch(NumberFormatException e){
		      System.out.println("Invalid Delay");
		      System.exit(1);
		  }
	      }
	      argc+=3;
          } else if (args[argc].equals("-peer_id") || args[argc].equals("-id")) {
	    try {
	      peer_identifier = Integer.parseInt(args[argc+1]);
	      argc += 2;
	    }

	    catch (NumberFormatException exc) {
	      // Forces usage message.
	      break;
	    }
	  } else if (argc == args.length - 1) {
	    app_propfile = args[argc];
	    ++argc;
	  } else
	    break;
	}
      }

      if (argc != args.length) {
	System.out.println("Usage: Demo.main [-with-gui] [-without-gui] [-timeout secs] [-peer_id id] [-alarm victimIP delay][property file]");
	System.exit(1);
      }

      try {
	FileInputStream	props_file = new FileInputStream(app_propfile);

	DemoProperties.load(props_file);
      }

      catch (FileNotFoundException fnf_exc) {
	System.out.println(app_propfile + ": Property file not found");
	System.exit(1);
      }

      catch (IOException io_exc) {
	System.out.println(app_propfile + ": Property file not readable");
	System.exit(1);
      }

      if (!gui_flag_set) {
	Boolean		b_gui_flag;

	b_gui_flag = DemoProperties.getBooleanProperty(DemoProperties.DEMO_GUI_FLAG);
	if (b_gui_flag != null)
	  with_gui = b_gui_flag.booleanValue();
      }

      if (!total_runtime_set) {
	total_runtime = DemoProperties.getIntegerProperty(DemoProperties.DEMO_TOTAL_RUNTIME);
	if (total_runtime == -1)
	  total_runtime = 0;
	else
	  total_runtime *= 1000;
      }
      /*
       * System.loadLibrary loads the kernel library generated by
       * the makefile using gcc's shared .o files
       *
       * Kernel_comm.init()
       * Initialization.  Opens the kernel modules virtual device drivers
       * for communication.
       *
       * kernel_comm.get_kernel_info()
       * This makes all the data in the kernel data structure available to
       * the application code.
       */

      System.loadLibrary("kernel_comm");
      kernel_comm.init();

      /*
       * declares a childs struct called child_info and gets a struct from
       * the C side which has all the childs information
       */
      childs child_info;

      child_info = new childs();
      kernel_comm.get_kernel_info(child_info);

      app = new Demo(with_gui, peer_identifier);      
      
      Component		glass_pane = null;

      if (app.gui_ != null)
	glass_pane = app.gui_.getGlassPane();

      if (app.service_.addResources(glass_pane)
	  && app.service_.addStaticRoutes(glass_pane)
	  && app.service_.addResourceAliases(glass_pane)
	  && app.service_.addLoadFactors(glass_pane)
	  && app.service_.addReforwarders(glass_pane)) {
	String		topo_config;

	topo_config = DemoProperties.getStringProperty(DemoProperties.TOPOLOGY_CONFIG);
	if (topo_config != null && !topo_config.equals("")) {
	  // Try parsing configuration...

	  IntfConfigParser	parser;
	  SystemOutLogger	sysout_logger = new SystemOutLogger();
	  boolean		parser_ret;

	  parser = new IntfConfigParser(sysout_logger);
	  parser_ret = parser.configure_string(app, topo_config, "Demo");

	  if (parser_ret) {
	      /*
	       * Kick off the stamp polling thread
	       */
	      StampingThread         stamping_thread = new StampingThread(app);
	      stamping_thread.start();
	      
	      while (!app.terminate_) {
		  try {
		  
		      synchronized(app) {
			  // stamping_thread.stop_running() will stop the thread.
			  if(alarm){
			      app.wait(delay);			
			      System.out.println("ALARM BROADCAST!!!!!!!!");
			      app.getDemoService().broadcastAlarm(victim);
			      alarm = false;
			  }
			  app.wait(total_runtime);
		      }
		      
		      if (total_runtime > 0)
			  break;
		  }
		  
		  catch (InterruptedException ev) {
		      break;
		  }
	      }
	  }
	  
	  sysout_logger.delete();
	}
      }
      
      System.exit(0);
    }
    
    catch (already_attached exc) {
	System.out.println("Error during Demo constructor: RouteManager or TopoManager");
	System.out.println("already attached to Layer (Demo) object.");
	System.out.println("-- Serious internal error: Should not see this exception raised.");
	exc.printStackTrace(System.out);
	System.exit(0);
    }
    
    catch (UnsupportedEncodingException exc) {
	System.out.println("Error during Demo constructor: UnsupportedEncodingException thrown");
	System.out.println("-- Serious internal error: Should not see this exception raised.");
	exc.printStackTrace(System.out);
	System.exit(0);
    }
    
    
    catch (Throwable exc) {
	System.out.println("Error during Demo:");
	exc.printStackTrace(System.out);
	System.exit(0);
    }
  }
}
