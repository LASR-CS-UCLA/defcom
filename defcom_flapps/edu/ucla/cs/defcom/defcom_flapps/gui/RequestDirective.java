/*------------------------------------------------------------------------
 * RequestDirective.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: RequestDirective.java,v 1.1 2003/11/18 21:31:36 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/org/aero/JFLAPPS/example/gui/RequestSend.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  Request>Directive menu action
 */

package edu.ucla.cs.defcom.defcom_flapps.gui;

import java.util.ArrayList;

import java.awt.*;
import java.awt.event.*;
import javax.swing.*;

import edu.ucla.cs.defcom.defcom_flapps.DemoGUI;
import edu.ucla.cs.defcom.defcom_flapps.UseDirective;

public class RequestDirective
  implements ActionListener
{
  /// The array of choices
  static ArrayList	choices_;
  /// The top-level JFrame
  DemoGUI		parent_;

  /// One-time initialization at class load
  static {
    choices_ = new ArrayList();

    choices_.add(UseDirective.DEFAULT_DIRECTIVE, new JRadioButton("Default/shortest path forwarding?"));
    choices_.add(UseDirective.LEAST_LOAD, new JRadioButton("Least load forwarding?"));
    choices_.add(UseDirective.PROP_LOAD, new JRadioButton("Proportional load forwarding?"));
    choices_.add(UseDirective.LEAST_LATENCY, new JRadioButton("Least latency forwarding?"));
    choices_.add(UseDirective.PROP_LATENCY, new JRadioButton("Proportional latency forwarding?"));
    choices_.add(UseDirective.PROP_LOADLAT, new JRadioButton("Proportional load/latency forwarding?"));
    choices_.add(UseDirective.BROADCAST, new JRadioButton("Broadcast forwarding?"));

    choices_.trimToSize();
  }

  /// The default constructor
  public RequestDirective(DemoGUI parent)
  {
    parent_ = parent;
  }

  /// What we do when an action is performed
  public void actionPerformed(ActionEvent ev)
  {
    if (ev.getID() != ActionEvent.ACTION_PERFORMED)
      return;

    final int		current = UseDirective.getDirective();
    ButtonGroup		directives_group;
    JPanel		directives_panel;
    int			height;

    directives_panel = new JPanel();
    directives_panel.setLayout(new GridLayout((int) Math.round((double) choices_.size() / 2.0), 2));
    directives_group = new ButtonGroup();

    for (int i = 0; i < choices_.size(); ++i) {
      JRadioButton	button;

      button = (JRadioButton) choices_.get(i);
      if (i == current)
	button.setSelected(true);
      else
	button.setSelected(false);

      directives_panel.add(button);
      directives_group.add(button);
    }

    int		result;

    result = JOptionPane.showConfirmDialog(parent_, directives_panel, "Set Forwarding Directive", JOptionPane.OK_CANCEL_OPTION,
					   JOptionPane.PLAIN_MESSAGE);

    for (int i = 0; i < choices_.size(); ++i) {
      JRadioButton	button;

      button = (JRadioButton) choices_.get(i);
      if (button.isSelected()) {
	UseDirective.setDirective(i);
	break;
      }
    }
  }
}
