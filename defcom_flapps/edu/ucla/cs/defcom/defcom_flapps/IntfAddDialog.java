/*------------------------------------------------------------------------
 * IntfAddDialog.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: IntfAddDialog.java,v 1.1 2003/11/18 21:31:35 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/IntfAddDialog.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  FLAPPS Demo GUI's Intf>Add dialog
 */

package edu.ucla.cs.defcom.defcom_flapps;

import java.awt.*;
import java.awt.event.*;
import javax.swing.*;

/**
 * Intf>Add dialog box
 * @ingroup jni_impl
 */
public class IntfAddDialog extends JDialog
{
  /// Dialog's exit status (true: Ok, false: Cancel)
  boolean		status_;
  /// Destination host name text field
  JTextField		desthost_field_;
  /// Destination port text field
  JTextField		destport_field_;
  /// Debug flag toggle
  JCheckBox		debug_option_;

  /// Dialog constructor
  public IntfAddDialog(DemoGUI owner)
  {
    super(owner, "Intf>Add", true);

    GridBagConstraints	gcon;
    Container		content_pane;
    JPanel		fields_;

    content_pane = getContentPane();
    content_pane.setLayout(new GridBagLayout());

    fields_ = new JPanel();
    fields_.setLayout(new GridBagLayout());

    // Dest host name:

    gcon = new GridBagConstraints(0, 0, 1, 1, 0.0, 0.0, GridBagConstraints.WEST, GridBagConstraints.NONE,
				  new Insets(1, 1, 1, 1), 0, 0);
    fields_.add(new JLabel("Destination host name", SwingConstants.LEFT), gcon);

    desthost_field_ = new JTextField(20);
    gcon = new GridBagConstraints(1, 0, 1, 1, 0.0, 0.0, GridBagConstraints.WEST, GridBagConstraints.NONE,
				  new Insets(1, 1, 1, 1), 0, 0);
    fields_.add(desthost_field_, gcon);

    // Dest control port:

    gcon = new GridBagConstraints(0, 1, 1, 1, 0.0, 0.0, GridBagConstraints.WEST, GridBagConstraints.NONE,
				  new Insets(1, 1, 1, 1), 0, 0);
    fields_.add(new JLabel("Destination control port", SwingConstants.LEFT), gcon);

    destport_field_ = new JTextField(5);
    gcon = new GridBagConstraints(1, 1, 1, 1, 0.0, 0.0, GridBagConstraints.WEST, GridBagConstraints.NONE,
				  new Insets(1, 1, 1, 1), 0, 0);
    fields_.add(destport_field_, gcon);

    // StaticTopoCon debug

    gcon = new GridBagConstraints(0, 2, 1, 1, 0.0, 0.0, GridBagConstraints.WEST, GridBagConstraints.NONE,
				  new Insets(1, 1, 1, 1), 0, 0);
    fields_.add(new JLabel("Debug enabled", SwingConstants.LEFT), gcon);
    
    gcon = new GridBagConstraints(1, 2, 1, 1, 0.0, 0.0, GridBagConstraints.WEST, GridBagConstraints.NONE,
				  new Insets(1, 1, 1, 1), 0, 0);
    debug_option_ = new JCheckBox("", false);
    fields_.add(debug_option_, gcon);

    // Add fields_ pane to dialog

    gcon = new GridBagConstraints(0, 0, GridBagConstraints.REMAINDER, 1, 0.0, 0.0, GridBagConstraints.CENTER,
				  GridBagConstraints.NONE, new Insets(1, 1, 1, 1), 0, 0);
    content_pane.add(fields_, gcon);

    JPanel		bpanel = new JPanel();
    JButton		ok_button = new JButton("Ok");
    JButton		cancel_button = new JButton("Cancel");

    bpanel.setLayout(new FlowLayout());

    gcon = new GridBagConstraints(0, 1, 1, 1, 0.0, 0.0, GridBagConstraints.CENTER, GridBagConstraints.NONE,
				  new Insets(1, 1, 1, 1), 0, 0);
    bpanel.add(ok_button, gcon);

    gcon = new GridBagConstraints(GridBagConstraints.RELATIVE, 1, 1, 1, 0.0, 0.0, GridBagConstraints.CENTER,
				  GridBagConstraints.NONE, new Insets(1, 1, 1, 1), 0, 0);
    bpanel.add(cancel_button, gcon);
    content_pane.add(bpanel);

    ok_button.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    status_ = true;
	    hide();
	  }
	}
      });

    cancel_button.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    status_ = false;
	    hide();
	  }
	}
      });

    pack();
  }

  /// Get the dialog's status
  public final boolean getStatus()
  {
    return status_;
  }

  /// Get the destination host name
  public String getDestHost()
  {
    return desthost_field_.getText();
  }

  /// Get the destination control port value
  public int getDestPort()
  {
    try {
      return Integer.parseInt(destport_field_.getText());
    }

    catch (NumberFormatException exc) {
      return -1;
    }
  }

  /// Get the debug flag's option state
  public boolean getDebugFlag()
  {
    return debug_option_.isSelected();
  }

  /// Reset dialog to some sane state
  public void resetDialog(boolean debug_flag)
  {
    status_ = false;
    debug_option_.setSelected(debug_flag);
    desthost_field_.setText("");
    destport_field_.setText("");
  }
}
