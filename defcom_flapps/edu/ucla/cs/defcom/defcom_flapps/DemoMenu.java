/*------------------------------------------------------------------------
 * DemoMenu.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: DemoMenu.java,v 1.1 2003/11/18 21:31:35 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/org/aero/JFLAPPS/example/DemoMenu.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  FLAPPS Demo GUI's menu bar
 */

package edu.ucla.cs.defcom.defcom_flapps;

import java.io.IOException;
import java.net.UnknownHostException;

import java.awt.*;
import java.awt.event.*;
import javax.swing.*;

import edu.ucla.cs.defcom.defcom_flapps.gui.*;

import org.aero.JFLAPPS.*;

import org.aero.JFLAPPS.Base.TopoManager;
import org.aero.JFLAPPS.Base.RouteManager;
import org.aero.JFLAPPS.Base.NetIntf;

import org.aero.JFLAPPS.Bundles.RawDVRouteProtoBundle;

import org.aero.JFLAPPS.Inet.StaticTopoCon;

/**
 * Demo application's menu bar
 *
 * @ingroup jni_impl
 */

public class DemoMenu extends JMenuBar
{
  /// The parent GUI object
  DemoGUI		demo_gui_;

  /// The constructor
  public DemoMenu(DemoGUI demo_gui)
  {
    demo_gui_ = demo_gui;

    setFont(new Font("sansserif", Font.BOLD, 11));

    JMenu		svc_menu = new ServiceMenu(demo_gui);
    JMenu		req_menu = new RequestMenu(demo_gui);
    JMenu		debug_menu = new JMenu("Debug");

    req_menu.setMnemonic((int) 'R');
    debug_menu.setMnemonic((int) 'D');

    add(new FileMenu(demo_gui));
    add(svc_menu);
    add(req_menu);
    add(debug_menu);

    // Global debug menu

    JMenu		topo_mgr_submenu = new JMenu("Topology Construction");
    JMenu		route_mgr_submenu = new JMenu("Routing Protocol Manager");
    JMenu		inet_intf_factory_submenu = new JMenu("InetNetIntf factory");
    JMenu		dvproto_submenu = new JMenu("Distance Vector Protocol");
    JMenu		demosvc_submenu = new JMenu("Demo Service");

    debug_menu.add(topo_mgr_submenu);
    debug_menu.add(route_mgr_submenu);
    debug_menu.add(inet_intf_factory_submenu);
    debug_menu.add(dvproto_submenu);
    debug_menu.add(demosvc_submenu);

    // Topology construction debug submenu

    JMenuItem		topomgr_debug_item = new JMenuItem("Debug flags");
    JMenuItem		topomgr_dump_intfs_item = new JMenuItem("Dump interface state");
    JMenuItem		topomgr_dump_protos_item = new JMenuItem("Dump protocols");

    topomgr_debug_item.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    Demo	demo_obj = demo_gui_.getDemoObject();
	    TopoManager	topo_mgr = demo_obj.getTopoManager();
	    long	debug_flags = topo_mgr.debugMask();
	    JPanel	debug_panel;
	    JCheckBox[]	debug_options;

	    debug_panel = new JPanel();
	    debug_panel.setLayout(new GridLayout(2, 1));

	    debug_options = new JCheckBox[2];

	    debug_options[0] = new JCheckBox("Show topology construction protocol registration");
	    debug_panel.add(debug_options[0]);

	    if ((debug_flags & TopoManager.DEBUG_PROTOS) != 0) {
	      debug_options[0].setSelected(true);
	    }

	    debug_options[1] = new JCheckBox("Show changes to interface state");
	    debug_panel.add(debug_options[1]);
	    if ((debug_flags & TopoManager.DEBUG_INTFS) != 0) {
	      debug_options[1].setSelected(true);
	    }

	    int		result;

	    result = JOptionPane.showConfirmDialog(demo_gui_, debug_panel, "Topology Manager Debug Flags",
	    					   JOptionPane.OK_CANCEL_OPTION, JOptionPane.PLAIN_MESSAGE);

	    if (result == JOptionPane.OK_OPTION) {
	      long	set_flags, reset_flags;

	      set_flags = 0;
	      reset_flags = 0;

	      if (debug_options[0].isSelected())
		set_flags |= TopoManager.DEBUG_PROTOS;
	      else
		reset_flags |= TopoManager.DEBUG_PROTOS;

	      if (debug_options[1].isSelected())
		set_flags |= TopoManager.DEBUG_INTFS;
	      else
		reset_flags |= TopoManager.DEBUG_INTFS;

	      topo_mgr.setDebug(set_flags);
	      topo_mgr.resetDebug(reset_flags);
	    }
	  }
	}
      });

    topomgr_dump_intfs_item.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    Demo	demo_obj = demo_gui_.getDemoObject();
	    TopoManager	topo_mgr = demo_obj.getTopoManager();
	    boolean	debug_set = true;

	    if (topo_mgr != null) {
	      if ((topo_mgr.debugMask() & TopoManager.DEBUG_INTFS) == 0) {
		debug_set = false;
		topo_mgr.setDebug(TopoManager.DEBUG_INTFS);
	      }

	      topo_mgr.dump_intfs(0);

	      if (!debug_set)
		topo_mgr.resetDebug(TopoManager.DEBUG_INTFS);
	    }
	  }
	}
      });

    topomgr_dump_protos_item.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    Demo	demo_obj = demo_gui_.getDemoObject();
	    TopoManager	topo_mgr = demo_obj.getTopoManager();
	    boolean	debug_set = true;

	    if (topo_mgr != null) {
	      if ((topo_mgr.debugMask() & TopoManager.DEBUG_PROTOS) == 0) {
		debug_set = false;
		topo_mgr.setDebug(TopoManager.DEBUG_PROTOS);
	      }

	      topo_mgr.dump_protocols(0);

	      if (!debug_set)
		topo_mgr.resetDebug(TopoManager.DEBUG_PROTOS);
	    }
	  }
	}
      });

    topo_mgr_submenu.add(topomgr_debug_item);
    topo_mgr_submenu.add(topomgr_dump_intfs_item);
    topo_mgr_submenu.add(topomgr_dump_protos_item);

    // Routing protocol manager debug submenu

    JMenuItem		rtmgr_debug_item = new JMenuItem("Debug flags");
    JMenuItem		rtmgr_dump_protos_item = new JMenuItem("Dump routing protocols");
    JMenuItem		rtmgr_dump_extformats_item = new JMenuItem("Dump external formatters");
    JMenuItem		rtmgr_dump_rprotocust_item = new JMenuItem("Dump routing protocol customizations");
    JMenuItem		rtmgr_dump_custextformats_item = new JMenuItem("Dump customization external formatters");

    rtmgr_debug_item.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    Demo		demo_obj = demo_gui_.getDemoObject();
	    RouteManager	rt_mgr = demo_obj.getRouteManager();
	    long		debug_flags = rt_mgr.debugMask();
	    JPanel		debug_panel;
	    JCheckBox[]		debug_options;

	    debug_panel = new JPanel();
	    debug_panel.setLayout(new GridLayout(5, 1));

	    debug_options = new JCheckBox[5];

	    debug_options[0] = new JCheckBox("Show route update change processing");
	    debug_panel.add(debug_options[0]);

	    if ((debug_flags & RouteManager.DEBUG_PROCESS_CHANGED) != 0) {
	      debug_options[0].setSelected(true);
	    }

	    debug_options[1] = new JCheckBox("Show routing protocol registration");
	    debug_panel.add(debug_options[1]);
	    if ((debug_flags & RouteManager.DEBUG_PROTOREG) != 0) {
	      debug_options[1].setSelected(true);
	    }

	    debug_options[2] = new JCheckBox("Show external formatter registration");
	    debug_panel.add(debug_options[2]);
	    if ((debug_flags & RouteManager.DEBUG_EXTFMTREG) != 0) {
	      debug_options[2].setSelected(true);
	    }

	    debug_options[3] = new JCheckBox("Show routing protocol customization registration");
	    debug_panel.add(debug_options[3]);
	    if ((debug_flags & RouteManager.DEBUG_CUSTOMREG) != 0) {
	      debug_options[3].setSelected(true);
	    }

	    debug_options[4] = new JCheckBox("Show routing protocol customization registration");
	    debug_panel.add(debug_options[4]);
	    if ((debug_flags & RouteManager.DEBUG_CUSTEXTFMTREG) != 0) {
	      debug_options[4].setSelected(true);
	    }

	    int		result;

	    result = JOptionPane.showConfirmDialog(demo_gui_, debug_panel, "Topology Manager Debug Flags",
	    					   JOptionPane.OK_CANCEL_OPTION, JOptionPane.PLAIN_MESSAGE);

	    if (result == JOptionPane.OK_OPTION) {
	      long	set_flags, reset_flags;

	      set_flags = 0;
	      reset_flags = 0;

	      if (debug_options[0].isSelected())
		set_flags |= RouteManager.DEBUG_PROCESS_CHANGED;
	      else
		reset_flags |= RouteManager.DEBUG_PROCESS_CHANGED;

	      if (debug_options[1].isSelected())
		set_flags |= RouteManager.DEBUG_PROTOREG;
	      else
		reset_flags |= RouteManager.DEBUG_PROTOREG;

	      if (debug_options[2].isSelected())
		set_flags |= RouteManager.DEBUG_EXTFMTREG;
	      else
		reset_flags |= RouteManager.DEBUG_EXTFMTREG;

	      if (debug_options[3].isSelected())
		set_flags |= RouteManager.DEBUG_CUSTOMREG;
	      else
		reset_flags |= RouteManager.DEBUG_CUSTOMREG;

	      if (debug_options[4].isSelected())
		set_flags |= RouteManager.DEBUG_CUSTEXTFMTREG;
	      else
		reset_flags |= RouteManager.DEBUG_CUSTEXTFMTREG;

	      rt_mgr.setDebug(set_flags);
	      rt_mgr.resetDebug(reset_flags);
	    }
	  }
	}
      });

    rtmgr_dump_protos_item.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    Demo		demo_obj = demo_gui_.getDemoObject();
	    RouteManager	rt_mgr = demo_obj.getRouteManager();
	    boolean	debug_set = true;

	    if (rt_mgr != null) {
	      if ((rt_mgr.debugMask() & RouteManager.DEBUG_PROTOREG) == 0) {
		debug_set = false;
		rt_mgr.setDebug(RouteManager.DEBUG_PROTOREG);
	      }

	      rt_mgr.dump_protos(0);

	      if (!debug_set)
		rt_mgr.resetDebug(RouteManager.DEBUG_PROTOREG);
	    }
	  }
	}
      });

    rtmgr_dump_extformats_item.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    Demo		demo_obj = demo_gui_.getDemoObject();
	    RouteManager	rt_mgr = demo_obj.getRouteManager();
	    boolean	debug_set = true;

	    if (rt_mgr != null) {
	      if ((rt_mgr.debugMask() & RouteManager.DEBUG_EXTFMTREG) == 0) {
		debug_set = false;
		rt_mgr.setDebug(RouteManager.DEBUG_EXTFMTREG);
	      }

	      rt_mgr.dump_extformats(0);

	      if (!debug_set)
		rt_mgr.resetDebug(RouteManager.DEBUG_EXTFMTREG);
	    }
	  }
	}
      });

    rtmgr_dump_rprotocust_item.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    Demo		demo_obj = demo_gui_.getDemoObject();
	    RouteManager	rt_mgr = demo_obj.getRouteManager();
	    boolean	debug_set = true;

	    if (rt_mgr != null) {
	      if ((rt_mgr.debugMask() & RouteManager.DEBUG_CUSTOMREG) == 0) {
		debug_set = false;
		rt_mgr.setDebug(RouteManager.DEBUG_CUSTOMREG);
	      }

	      rt_mgr.dump_rprotocust(0);

	      if (!debug_set)
		rt_mgr.resetDebug(RouteManager.DEBUG_CUSTOMREG);
	    }
	  }
	}
      });

    rtmgr_dump_custextformats_item.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    Demo		demo_obj = demo_gui_.getDemoObject();
	    RouteManager	rt_mgr = demo_obj.getRouteManager();
	    boolean		debug_set = true;

	    if (rt_mgr != null) {
	      if ((rt_mgr.debugMask() & RouteManager.DEBUG_CUSTEXTFMTREG) == 0) {
		debug_set = false;
		rt_mgr.setDebug(RouteManager.DEBUG_CUSTEXTFMTREG);
	      }

	      rt_mgr.dump_custextformats(0);

	      if (!debug_set)
		rt_mgr.resetDebug(RouteManager.DEBUG_CUSTEXTFMTREG);
	    }
	  }
	}
      });

    route_mgr_submenu.add(rtmgr_debug_item);
    route_mgr_submenu.add(rtmgr_dump_protos_item);
    route_mgr_submenu.add(rtmgr_dump_extformats_item);
    route_mgr_submenu.add(rtmgr_dump_rprotocust_item);
    route_mgr_submenu.add(rtmgr_dump_custextformats_item);

    // InetNetIntf Factory debug submenu

    JMenuItem		inetnetintf_debug_item = new JMenuItem("Default debug flags");

    inetnetintf_debug_item.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    Demo			demo_obj = demo_gui_.getDemoObject();
	    DemoInetNetIntfFactory	intf_fact = demo_obj.getNetIntfFactory();
	    long			debug_flags = intf_fact.defDebugFlags();
	    JPanel			debug_panel;
	    JCheckBox[]			debug_options;

	    debug_panel = new JPanel();
	    debug_panel.setLayout(new GridLayout(3, 1));

	    debug_options = new JCheckBox[3];

	    debug_options[0] = new JCheckBox("Show interface routing & external formatter state");
	    debug_panel.add(debug_options[0]);

	    if ((debug_flags & NetIntf.DEBUG_INTFRSTATE) != 0) {
	      debug_options[0].setSelected(true);
	    }

	    debug_options[1] = new JCheckBox("Show received routing update processing");
	    debug_panel.add(debug_options[1]);
	    if ((debug_flags & NetIntf.DEBUG_RECV_ROUTECHUNK) != 0) {
	      debug_options[1].setSelected(true);
	    }

	    debug_options[2] = new JCheckBox("Show routing update contents");
	    debug_panel.add(debug_options[2]);
	    if ((debug_flags & NetIntf.DEBUG_DUMP_BUFFER) != 0) {
	      debug_options[2].setSelected(true);
	    }

	    int		result;

	    result = JOptionPane.showConfirmDialog(demo_gui_, debug_panel, "Default Interface Debug Flags",
	    					   JOptionPane.OK_CANCEL_OPTION, JOptionPane.PLAIN_MESSAGE);

	    if (result == JOptionPane.OK_OPTION) {
	      long	set_flags, reset_flags;

	      set_flags = 0;
	      reset_flags = 0;

	      if (debug_options[0].isSelected())
		set_flags |= NetIntf.DEBUG_INTFRSTATE;
	      else
		reset_flags |= NetIntf.DEBUG_INTFRSTATE;

	      if (debug_options[1].isSelected())
		set_flags |= NetIntf.DEBUG_RECV_ROUTECHUNK;
	      else
		reset_flags |= NetIntf.DEBUG_RECV_ROUTECHUNK;

	      if (debug_options[2].isSelected())
		set_flags |= NetIntf.DEBUG_DUMP_BUFFER;
	      else
		reset_flags |= NetIntf.DEBUG_DUMP_BUFFER;

	      intf_fact.setDefDebug(set_flags);
	      intf_fact.resetDefDebug(reset_flags);
	    }
	  }
	}
      });

    inet_intf_factory_submenu.add(inetnetintf_debug_item);

    // Distance-vector protocol debug submenu

    JMenuItem		dvdebug_item = new JMenuItem("Default debug flags");

    dvdebug_item.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    Demo		demo_obj = demo_gui_.getDemoObject();
	    DVRProtoFactory	dv_fact = RawDVRouteProtoBundle.getRProtoFactory();
	    long		debug_flags = dv_fact.defDebugMask();
	    JPanel		debug_panel;
	    JCheckBox[]		debug_options;

	    debug_panel = new JPanel();
	    debug_panel.setLayout(new GridLayout(2, 1));

	    debug_options = new JCheckBox[2];

	    debug_options[0] = new JCheckBox("Show generated protocol events");
	    debug_panel.add(debug_options[0]);

	    if ((debug_flags & DVRouteProto.DEBUG_SCHEDULE) != 0) {
	      debug_options[0].setSelected(true);
	    }

	    debug_options[1] = new JCheckBox("Show route item processing");
	    debug_panel.add(debug_options[1]);
	    if ((debug_flags & DVRouteProto.DEBUG_ROUTE_ITEM) != 0) {
	      debug_options[1].setSelected(true);
	    }

	    int		result;

	    result = JOptionPane.showConfirmDialog(demo_gui_, debug_panel, "Default Distance Vector Debug Flags",
	    					   JOptionPane.OK_CANCEL_OPTION, JOptionPane.PLAIN_MESSAGE);

	    if (result == JOptionPane.OK_OPTION) {
	      long	set_flags, reset_flags;

	      set_flags = 0;
	      reset_flags = 0;

	      if (debug_options[0].isSelected())
		set_flags |= DVRouteProto.DEBUG_SCHEDULE;
	      else
		reset_flags |= DVRouteProto.DEBUG_SCHEDULE;

	      if (debug_options[1].isSelected())
		set_flags |= DVRouteProto.DEBUG_ROUTE_ITEM;
	      else
		reset_flags |= DVRouteProto.DEBUG_ROUTE_ITEM;

	      dv_fact.setDefDebug(set_flags);
	      dv_fact.resetDefDebug(reset_flags);
	    }
	  }
	}
      });

    dvproto_submenu.add(dvdebug_item);

    // Demo service debug menu

    JMenuItem		demosvc_flags_item = new JMenuItem("Debug flags");
    JMenuItem		demosvc_dump_item = new JMenuItem("Dump internals");
    JMenuItem		demosvc_dump_rxu = new JMenuItem("Dump RXU");

    demosvc_flags_item.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	  }
	}
      });

    demosvc_dump_item.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    Demo		demo_obj = demo_gui_.getDemoObject();
	    DemoService		demo_svc = demo_obj.getDemoService();

	    demo_svc.dump();
	  }
	}
      });

    demosvc_dump_rxu.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    Demo		demo_obj = demo_gui_.getDemoObject();
	    DemoService		demo_svc = demo_obj.getDemoService();

	    demo_svc.dump_rxu();
	  }
	}
      });

    demosvc_submenu.add(demosvc_flags_item);
    demosvc_submenu.add(demosvc_dump_item);
    demosvc_submenu.add(demosvc_dump_rxu);
  }
}

//----------------------------------------------------------------------

class TopoConActions
{
  static void tweakDebugFlags(DemoGUI demo_gui)
  {
  }
}
