/*------------------------------------------------------------------------
 * RequestSend.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: RequestSend.java,v 1.1 2003/11/18 21:31:36 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/org/aero/JFLAPPS/example/gui/RequestSend.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  Request>Send menu action
 */

package edu.ucla.cs.defcom.defcom_flapps.gui;

import java.awt.*;
import java.awt.event.*;
import javax.swing.*;

import org.aero.JFLAPPS.Base.Service;
import org.aero.JFLAPPS.Base.ForwDirective;

import org.aero.JFLAPPS.missing_forw_behavior;
import org.aero.JFLAPPS.forward_exception;
import org.aero.JFLAPPS.FInterlock;

import edu.ucla.cs.defcom.defcom_flapps.Demo;
import edu.ucla.cs.defcom.defcom_flapps.DemoService;
import edu.ucla.cs.defcom.defcom_flapps.DemoGUI;
import edu.ucla.cs.defcom.defcom_flapps.UseDirective;

public class RequestSend
  implements ActionListener
{
  /// The top-level frame
  DemoGUI		parent_;

  /// Constructor
  public RequestSend(DemoGUI parent)
  {
    parent_ = parent;
  }

  /// What we do when an action is performed
  public void actionPerformed(ActionEvent ev)
  {
    if (ev.getID() != ActionEvent.ACTION_PERFORMED)
      return;

    JPanel		req_panel;
    JTextField		res_name;
    JTextField		mesg;

    GridBagLayout	gbag;
    GridBagConstraints	gcon;
    int			row;
    JLabel		label;
    Font		field_font;
    FontMetrics		fm;
   int			char_width;
    int			char_height;

    gbag = new GridBagLayout();
    row = 0;

    req_panel = new JPanel();
    req_panel.setLayout(gbag);

    label = new JLabel("Resource name:");
    req_panel.add(label);

    gcon = new GridBagConstraints(0, row, 1, 1, 0.0, 0.0, GridBagConstraints.NORTHEAST, GridBagConstraints.HORIZONTAL,
				  new Insets(0, 0, 0, 0), 0, 0);
    gbag.setConstraints(label, gcon);

    res_name = new JTextField();
    fm = res_name.getFontMetrics(res_name.getFont());
    char_width = fm.charWidth('n');
    char_height = fm.getHeight();
    res_name.setPreferredSize(new Dimension(char_width * 20, char_height + 5));
    req_panel.add(res_name);

    gcon = new GridBagConstraints(0, ++row, 1, 1, 1.0, 1.0, GridBagConstraints.NORTHEAST, GridBagConstraints.HORIZONTAL,
				  new Insets(0, 0, 0, 0), 0, 0);
    gbag.setConstraints(res_name, gcon);

    ++row;

    label = new JLabel("Message:");
    req_panel.add(label);
    gcon = new GridBagConstraints(0, row, 1, 1, 0.0, 0.0, GridBagConstraints.NORTHEAST, GridBagConstraints.HORIZONTAL,
				  new Insets(0, 0, 0, 0), 0, 0);
    gbag.setConstraints(label, gcon);

    mesg = new JTextField();
    fm = mesg.getFontMetrics(mesg.getFont());
    char_width = fm.charWidth('n');
    char_height = fm.getHeight();
    res_name.setPreferredSize(new Dimension(char_width * 20, char_height + 5));
    req_panel.add(mesg);
    gcon = new GridBagConstraints(0, ++row, 1, 1, 1.0, 1.0, GridBagConstraints.NORTHEAST, GridBagConstraints.HORIZONTAL,
				  new Insets(0, 0, 0, 0), 0, 0);
    gbag.setConstraints(mesg, gcon);

    ++row;

    int		result;

    result = JOptionPane.showConfirmDialog(parent_, req_panel, "Send request", JOptionPane.OK_CANCEL_OPTION,
					   JOptionPane.PLAIN_MESSAGE);
    if (result == JOptionPane.OK_OPTION) {
      final Demo		demo_obj = parent_.getDemoObject();
      final DemoService		svc = demo_obj.getDemoService();

      try {
	svc.send_request(res_name.getText(), mesg.getText());
      }

      catch (forward_exception forw_exc) {
	JOptionPane.showMessageDialog(parent_, forw_exc.toString(), "Cannot send request", JOptionPane.ERROR_MESSAGE);
      }

      catch (missing_forw_behavior behav_exc) {
	JOptionPane.showMessageDialog(parent_, behav_exc.toString(), "Cannot send request", JOptionPane.ERROR_MESSAGE);
      }

      catch (Throwable java_exc) {
	JOptionPane.showMessageDialog(parent_, java_exc.toString(), "Cannot send request", JOptionPane.ERROR_MESSAGE);
      }
    }
  }
}
