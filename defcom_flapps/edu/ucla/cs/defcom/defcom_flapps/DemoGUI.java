/*------------------------------------------------------------------------
 * DemoGUI.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: DemoGUI.java,v 1.1 2003/11/18 21:31:35 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/DemoGUI.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  FLAPPS Demo application's GUI
 */

package edu.ucla.cs.defcom.defcom_flapps;

import java.awt.*;
import java.awt.event.*;
import javax.swing.*;

import org.aero.JFLAPPS.NetIntfEvent;

import org.aero.JFLAPPS.Base.Layer;
import org.aero.JFLAPPS.Base.Service;
import org.aero.JFLAPPS.Base.NetIntf;
import org.aero.JFLAPPS.Base.MsgLogger;
import org.aero.JFLAPPS.Base.NSpaceChain;
import org.aero.JFLAPPS.Base.Service;
import org.aero.JFLAPPS.Inet.InetNetIntf;

/// The Demo GUI object
/**
 * @ingroup jni_impl
 */

public class DemoGUI
  extends JFrame
  implements NetIntfEvent
{
  /// The Demo object
  Demo			demo_obj_;
  /// Menu bar
  DemoMenu		menu_bar_;
  /// The widget where we display messages
  JTextArea		msg_area_;
  /// Interface panel
  IntfPanel		intf_panel_;
  /// Separator widget
  JSeparator		sep;

  /// The GUI's constructor
  public DemoGUI(Demo demo_obj)
  {
    super();

    String 		title;

    title = "FLAPPS Demo";
    if (demo_obj.getPeerIdentifier() > 0)
      title += " id: " + demo_obj.getPeerIdentifier();

    setTitle(title);

    int			row;
    GridBagConstraints	gcon;

    demo_obj_ = demo_obj;

    addWindowListener(new WindowAdapter()
      {
	public void windowClosing(WindowEvent e) {
	  System.exit(0);
	}
      });

    Container		content_pane = getContentPane();
    GridBagLayout	gbag = new GridBagLayout();

    content_pane.setLayout(gbag);
    row = 0;

    // Menu bar

    gcon = new GridBagConstraints(0, row, GridBagConstraints.REMAINDER, 1, 0.0, 0.0, GridBagConstraints.NORTHEAST,
				  GridBagConstraints.HORIZONTAL, new Insets(0, 0, 0, 0), 0, 0);

    menu_bar_ = new DemoMenu(this);
    menu_bar_.setMinimumSize(menu_bar_.getPreferredSize());

    content_pane.add(menu_bar_);
    gbag.setConstraints(menu_bar_, gcon);

    // Interface panel

    gcon = new GridBagConstraints(0, ++row, GridBagConstraints.REMAINDER, 1, 0.0, 0.0, GridBagConstraints.NORTHEAST,
				  GridBagConstraints.BOTH, new Insets(0, 0, 0, 0), 0, 0);
    intf_panel_ = new IntfPanel();
    content_pane.add(intf_panel_);
    gbag.setConstraints(intf_panel_, gcon);

    // Separator

    gcon = new GridBagConstraints(0, ++row, GridBagConstraints.REMAINDER, 1, 0.0, 0.0, GridBagConstraints.NORTHEAST,
				  GridBagConstraints.HORIZONTAL, new Insets(0, 0, 0, 0), 0, 0);
    sep = new JSeparator();
    content_pane.add(sep);
    gbag.setConstraints(sep, gcon);

    // Logging text area:

    Font		mono_font = new Font("Monospaced", Font.PLAIN, 12);
    final int		panel_cols = 80;
    final int		panel_rows = 18;

    msg_area_ = new JTextArea();
    msg_area_.setEditable(false);
    msg_area_.setFont(mono_font);

    FontMetrics		fm = msg_area_.getFontMetrics(mono_font);
    int			char_width = fm.charWidth('n');
    int			char_height = fm.getHeight();

    JScrollPane 	spane = new JScrollPane(msg_area_,
    						ScrollPaneConstants.VERTICAL_SCROLLBAR_AS_NEEDED,
						ScrollPaneConstants.HORIZONTAL_SCROLLBAR_AS_NEEDED);

    spane.setPreferredSize(new Dimension(char_width * panel_cols, char_height * panel_rows));

    gcon = new GridBagConstraints(0, ++row, GridBagConstraints.REMAINDER, 1, 1.0, 1.0, GridBagConstraints.NORTHEAST,
    				  GridBagConstraints.BOTH, new Insets(0, 0, 0, 0), 0, 0);
    content_pane.add(spane);
    gbag.setConstraints(spane, gcon);

    // Make GUI visible, since FLAPPS will spew data into the logger
    // object

    pack();
    setVisible(true);
  }

  /// Get the message text area object
  /**
   * PaneLogger needs this to actually spew output
   */
  public JTextArea getMsgTextArea()
  {
    return msg_area_;
  }

  /// Get the demo object
  /**
   * Menu item objects need to access the demo object, notably
   * "File>Quit", which terminates the demo.
   */
  public Demo getDemoObject()
  {
    return demo_obj_;
  }

  /// Get the DemoMenu object
  DemoMenu getMenuObject()
  {
    return menu_bar_;
  }

  /// Get the interface panel
  public IntfPanel getIntfPanel()
  {
    return intf_panel_;
  }

  /// NetIntfEvent new_interface method
  public void new_interface(NetIntf intf)
  {
    if (intf_panel_ != null) {
      InetNetIntf	inet_intf = (InetNetIntf) intf;

      if (inet_intf != null) {
	SwingUtilities.invokeLater(new AddNewPeerIntf(intf_panel_, inet_intf));
      }
    }
  }

  /// NetIntfEvent service_interface method
  public void service_interface(Service service, NetIntf intf)
  {
    /* NOP */
  }

  //------------------------------------------------------------------------
  /// Add interface to the Interface panel

  class AddNewPeerIntf
    implements Runnable
  {
    /// The GUI's peer network interface panel
    IntfPanel		intf_panel_;
    /// The peer network interface to be added
    InetNetIntf		intf_;

    public AddNewPeerIntf(IntfPanel panel, InetNetIntf intf)
    {
      intf_panel_ = panel;
      intf_ = intf;
    }

    public void run()
    {
      intf_panel_.add(intf_);
    }
  }
}
