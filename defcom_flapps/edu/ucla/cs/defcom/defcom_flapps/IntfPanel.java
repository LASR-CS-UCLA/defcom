/*------------------------------------------------------------------------
 * IntfPanel.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: IntfPanel.java,v 1.1 2003/11/18 21:31:35 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/IntfPanel.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  FLAPPS Intf>Available Interfaces submenu
 */

package edu.ucla.cs.defcom.defcom_flapps;

import java.util.LinkedList;

import java.awt.*;
import java.awt.event.*;
import javax.swing.*;

import org.aero.JFLAPPS.Base.FrameNetIntf;

// import org.aero.JFLAPPS.example.DemoGUI;

/**
 * Intf>Available Interfaces submenu
 * @ingroup jni_impl
 */
public class IntfPanel
  extends JPanel
{
  /// The "empty" menu selection
  JLabel		empty_item_;
  /// Linked list of available interfaces
  LinkedList		avail_intfs_;

  /// The constructor
  public IntfPanel()
  {
    super();

    setLayout(new GridLayout(0, 1));

    empty_item_ = new JLabel("<No Peer Network Virtual Interfaces>", SwingConstants.LEFT);
    add(empty_item_);

    avail_intfs_ = new LinkedList();
  }

  /// Add a new interface to the available interfaces
  public IntfPanelItem add(FrameNetIntf intf)
  {
    if (avail_intfs_.size() == 0) {
      // Eliminate the "no interfaces" menu item, since now we have one...
      remove(empty_item_);
    }

    IntfPanelItem	intf_item = new IntfPanelItem(intf);

    add(intf_item);
    avail_intfs_.addLast(intf_item);
    revalidate();

    return intf_item;
  }
}
