/*------------------------------------------------------------------------
 * IntfPanelDebugItem.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: IntfPanelDebugItem.java,v 1.1 2003/11/18 21:31:35 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/IntfPanelDebugItem.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  Interface panel debug object
 */

package edu.ucla.cs.defcom.defcom_flapps;

import java.awt.*;
import java.awt.event.*;
import javax.swing.*;

import org.aero.JFLAPPS.Base.NetIntf;
import org.aero.JFLAPPS.Base.FrameNetIntf;

//------------------------------------------------------------------------
/**
 * @ingroup jni_impl
 */

class IntfPanelDebugItem
  extends JButton
{
  /// The FrameNetIntf whose debug flags we tweak
  FrameNetIntf		intf_;

  /// The constructor
  public IntfPanelDebugItem(FrameNetIntf intf)
  {
    super("Debug");

    setFont(new Font("sansserif", Font.PLAIN, 10));

    intf_ = intf;

    addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    tweakDebugFlags();
	  }
	}
      });
  }

  /// Tweak the debug flags via a dialog
  public void tweakDebugFlags()
  {
    long	debug_flags = intf_.debugMask();
    JPanel	debug_panel;
    JCheckBox[]	debug_options;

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

    result = JOptionPane.showConfirmDialog(this, debug_panel, "Interface Debug Flags", JOptionPane.OK_CANCEL_OPTION,
					   JOptionPane.PLAIN_MESSAGE);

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

      intf_.setDebug(set_flags);
      intf_.resetDebug(reset_flags);
    }
  }
}
