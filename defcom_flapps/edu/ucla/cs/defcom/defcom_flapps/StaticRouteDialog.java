/*------------------------------------------------------------------------
 * StaticRouteDialog.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: StaticRouteDialog.java,v 1.1 2003/11/18 21:31:35 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/StaticRouteDialog.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  FLAPPS Demo GUI's static route dialog box
 */

package edu.ucla.cs.defcom.defcom_flapps;

import java.awt.*;
import java.awt.event.*;
import javax.swing.*;

/**
 * Static route dialog box
 * @ingroup jni_impl
 */
public class StaticRouteDialog extends JDialog
{
  /// Ok (true) or Cancel (false)
  boolean	status_;
  /// Delimeter text field
  JTextField	delim_field_;
  /// Wildcard text field
  JTextField	wcard_field_;
  /// Resource name text field
  JTextField	resname_field_;

  public StaticRouteDialog(DemoGUI owner)
  {
    super(owner, "Service>Add Static Resource", true);

    status_ = false;		// Assume cancel state

    JPanel		fields_;
    Container		content_pane;
    GridBagConstraints	gcon;

    content_pane = getContentPane();
    content_pane.setLayout(new GridBagLayout());

    fields_ = new JPanel();
    fields_.setLayout(new GridBagLayout());

    gcon = new GridBagConstraints(0, 0, 1, 1, 0.0, 0.0, GridBagConstraints.WEST, GridBagConstraints.NONE,
				  new Insets(1, 1, 1, 1), 0, 0);
    fields_.add(new JLabel("Delimeter", SwingConstants.LEFT), gcon);

    delim_field_ = new JTextField(4);
    gcon = new GridBagConstraints(GridBagConstraints.RELATIVE, 0, 1, 1, 0.0, 0.0, GridBagConstraints.WEST,
				  GridBagConstraints.NONE, new Insets(1, 1, 1, 1), 0, 0);
    fields_.add(delim_field_, gcon);

    gcon = new GridBagConstraints(0, 1, 1, 1, 0.0, 0.0, GridBagConstraints.WEST, GridBagConstraints.NONE,
				  new Insets(1, 1, 1, 1), 0, 0);
    fields_.add(new JLabel("Wildcard", SwingConstants.LEFT), gcon);

    wcard_field_ = new JTextField(4);
    gcon = new GridBagConstraints(GridBagConstraints.RELATIVE, 1, 1, 1, 0.0, 0.0, GridBagConstraints.WEST,
				  GridBagConstraints.NONE, new Insets(1, 1, 1, 1), 0, 0);
    fields_.add(wcard_field_, gcon);

    gcon = new GridBagConstraints(0, 2, 1, 1, 0.0, 0.0, GridBagConstraints.WEST, GridBagConstraints.NONE,
				  new Insets(1, 1, 1, 1), 0, 0);

    fields_.add(new JLabel("Resource Name"), gcon);

    resname_field_ = new JTextField(20);
    gcon = new GridBagConstraints(GridBagConstraints.RELATIVE, 2, GridBagConstraints.REMAINDER, 1, 0.0, 0.0,
				  GridBagConstraints.WEST, GridBagConstraints.NONE, new Insets(1, 1, 1, 1), 0, 0);
    fields_.add(resname_field_, gcon);

    gcon = new GridBagConstraints(0, 0, GridBagConstraints.REMAINDER, 1, 0.0, 0.0, GridBagConstraints.WEST,
				  GridBagConstraints.BOTH, new Insets(1, 1, 1, 1), 0, 0);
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

  /// Get the status flag
  public final boolean getStatus()
  {
    return status_;
  }

  /// Get the delimeter field's string
  public String getDelimeterString()
  {
    return delim_field_.getText();
  }

  /// Get the wildcard field's string
  public String getWildcardString()
  {
    return wcard_field_.getText();
  }

  /// Get the resource name field's string
  public String getResourceNameString()
  {
    return resname_field_.getText();
  }

  /// Reset the dialog's values
  public void resetDialog(String delimeter, String wildcard)
  {
    status_ = false;
    delim_field_.setText(delimeter);
    wcard_field_.setText(wildcard);
    resname_field_.setText("");
  }
}
