/*------------------------------------------------------------------------
 * IntfPanelItem.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: IntfPanelItem.java,v 1.1 2003/11/18 21:31:35 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/IntfPanelItem.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  Individual interface panel GUI objects
 */

package edu.ucla.cs.defcom.defcom_flapps;

import java.net.URL;

import java.lang.reflect.InvocationTargetException;

import java.awt.*;
import java.awt.event.*;
import javax.swing.*;

import org.aero.JFLAPPS.Base.NetIntf;
import org.aero.JFLAPPS.Base.FrameNetIntf;

//------------------------------------------------------------------------
/**
 * Interface status panel
 * @ingroup jni_impl
 */
class IntfPanelItem
  extends JPanel
{
  final static int	descrip_cols = 45;
  static ImageIcon	connector_icon;
  static ImageIcon	noactivity_icon;
  static ImageIcon	sendactivity_icon;
  static ImageIcon	recvactivity_icon;

  JLabel		route_activity_label_;
  JLabel		req_activity_label_;

  /// Load icons at initialization
  static {
    URL			image_url;
    
    image_url = ClassLoader.getSystemResource("org/aero/JFLAPPS/example/DataConnection.png");
    connector_icon = null;
    if (image_url != null) {
      connector_icon = new ImageIcon(image_url, "connector");
    }
    
    image_url = ClassLoader.getSystemResource("org/aero/JFLAPPS/example/noactivity.png");
    noactivity_icon = null;
    if (image_url != null) {
      noactivity_icon = new ImageIcon(image_url, "no activity");
    }
    
    image_url = ClassLoader.getSystemResource("org/aero/JFLAPPS/example/sendactivity.png");
    sendactivity_icon = null;
    if (image_url != null) {
      sendactivity_icon = new ImageIcon(image_url, "send activity");
    }
    
    image_url = ClassLoader.getSystemResource("org/aero/JFLAPPS/example/recvactivity.png");
    recvactivity_icon = null;
    if (image_url != null) {
      recvactivity_icon = new ImageIcon(image_url, "recv activity");
    }
  }

  /// The constructor
  public IntfPanelItem(FrameNetIntf intf)
  {
    super();

    GridBagLayout	gbag;
    GridBagConstraints	gcon;
    int			col = -1;

    gbag = new GridBagLayout();
    setLayout(gbag);

    JLabel		connector_label = null;

    if (connector_icon != null) {
      connector_label = new JLabel(connector_icon);

      gcon = new GridBagConstraints(++col, 0, 1, 1, 0.0, 0.0, GridBagConstraints.CENTER,
				    GridBagConstraints.NONE, new Insets(0, 0, 0, 0), 0, 0);
      gbag.setConstraints(connector_label, gcon);
    }

    route_activity_label_ = null;
    if (noactivity_icon != null) {
      route_activity_label_ = new JLabel(noactivity_icon);

      gcon = new GridBagConstraints(++col, 0, 1, 1, 0.0, 0.0, GridBagConstraints.CENTER,
				    GridBagConstraints.NONE, new Insets(0, 0, 0, 0), 0, 0);
      gbag.setConstraints(route_activity_label_, gcon);
    }

    req_activity_label_ = null;
    if (noactivity_icon != null) {
      req_activity_label_ = new JLabel(noactivity_icon);

      gcon = new GridBagConstraints(++col, 0, 1, 1, 0.0, 0.0, GridBagConstraints.CENTER,
				    GridBagConstraints.NONE, new Insets(0, 0, 0, 0), 0, 0);
      gbag.setConstraints(req_activity_label_, gcon);
    }

    Font		sserif_font = new Font("sansserif", Font.PLAIN, 11);

    JLabel		descrip;
    String		descrip_string;

    descrip = new JLabel(intf.one_line_summary(), SwingConstants.LEFT);
    descrip.setFont(sserif_font);

    FontMetrics		fm = descrip.getFontMetrics(sserif_font);
    int			char_width = fm.charWidth('m');
    int			char_height = fm.getHeight();
    Dimension		dim;
    
    dim = new Dimension(char_width * descrip_cols, char_height);
    descrip.setMinimumSize(dim);
    descrip.setMaximumSize(dim);
    descrip.setPreferredSize(dim);

    gcon = new GridBagConstraints(++col, 0, 1, 1, 0.0, 0.0, GridBagConstraints.WEST,
    				  GridBagConstraints.NONE, new Insets(0, 2, 0, 2), 0, 0);
    gbag.setConstraints(descrip, gcon);

    JLabel		spacer;

    spacer = new JLabel("");
    spacer.setFont(sserif_font);

    gcon = new GridBagConstraints(++col, 0, 1, 1, 1.0, 1.0, GridBagConstraints.NORTHWEST,
    				  GridBagConstraints.HORIZONTAL, new Insets(0, 0, 0, 0), 0, 0);
    gbag.setConstraints(spacer, gcon);

    IntfPanelDebugItem	debug_item;

    debug_item = new IntfPanelDebugItem(intf);

    gcon = new GridBagConstraints(++col, 0, 1, 1, 0.0, 0.0, GridBagConstraints.EAST,
    				  GridBagConstraints.NONE, new Insets(0, 0, 0, 0), 0, 0);
    gbag.setConstraints(debug_item, gcon);

    if (connector_label != null)
      add(connector_label);

    if (route_activity_label_ != null)
      add(route_activity_label_);

    if (req_activity_label_ != null)
      add(req_activity_label_);

    add(descrip);
    add(spacer);
    add(debug_item);
  }

  /// Indicate route send activity
  public void routeSendActivity(boolean state)
  {
    if (route_activity_label_ == null)
      return;

    ImageIcon		icon_state = null;

    if (state == true && sendactivity_icon != null) {
      icon_state = sendactivity_icon;
    } else if (state == false && noactivity_icon != null) {
      icon_state = noactivity_icon;
    }

    if (icon_state != null) {
      if (SwingUtilities.isEventDispatchThread()) {
	route_activity_label_.setIcon(icon_state);
      } else {
	// Create Runnable that will queue things inside the Swing event dispatch
	// thread

	try {
	  SwingUtilities.invokeAndWait(new DelayedIconChange(route_activity_label_, icon_state));
	}

	catch (InterruptedException exc) { /* ignored */ }

	catch (InvocationTargetException exc_2) { /* ignored */ }
      }
    }
  }

  /// Indicate route send activity
  public void routeRecvActivity(boolean state)
  {
    if (route_activity_label_ == null)
      return;

    ImageIcon		icon_state = null;

    if (state == true && recvactivity_icon != null) {
      icon_state = recvactivity_icon;
    } else if (state == false && noactivity_icon != null) {
      icon_state = noactivity_icon;
    }

    if (icon_state != null) {
      if (SwingUtilities.isEventDispatchThread()) {
	route_activity_label_.setIcon(icon_state);
      } else {
	// Create Runnable that will queue things inside the Swing event dispatch
	// thread

	try {
	  SwingUtilities.invokeAndWait(new DelayedIconChange(route_activity_label_, icon_state));
	}

	catch (InterruptedException exc) { /* ignored */ }

	catch (InvocationTargetException exc_2) { /* ignored */ }
      }
    }
  }

  /// Indicate request send activity
  public void requestSendActivity(boolean state)
  {
    if (req_activity_label_ == null)
      return;

    ImageIcon		icon_state = null;

    if (state == true && sendactivity_icon != null) {
      icon_state = sendactivity_icon;
    } else if (state == false && noactivity_icon != null) {
      icon_state = noactivity_icon;
    }

    if (icon_state != null) {
      if (SwingUtilities.isEventDispatchThread()) {
	req_activity_label_.setIcon(icon_state);
      } else {
	// Create Runnable that will queue things inside the Swing event dispatch
	// thread

	try {
	  SwingUtilities.invokeAndWait(new DelayedIconChange(req_activity_label_, icon_state));
	}

	catch (InterruptedException exc) { /* ignored */ }

	catch (InvocationTargetException exc_2) { /* ignored */ }
      }
    }
  }

  /// Indicate route send activity
  public void requestRecvActivity(boolean state)
  {
    if (req_activity_label_ == null)
      return;

    ImageIcon		icon_state = null;

    if (state == true && recvactivity_icon != null) {
      icon_state = recvactivity_icon;
    } else if (state == false && noactivity_icon != null) {
      icon_state = noactivity_icon;
    }

    if (icon_state != null) {
      if (SwingUtilities.isEventDispatchThread()) {
	req_activity_label_.setIcon(icon_state);
      } else {
	// Create Runnable that will queue things inside the Swing event dispatch
	// thread

	try {
	  SwingUtilities.invokeAndWait(new DelayedIconChange(req_activity_label_, icon_state));
	}

	catch (InterruptedException exc) { /* ignored */ }

	catch (InvocationTargetException exc_2) { /* ignored */ }
      }
    }
  }
}

//------------------------------------------------------------------------
/// Change an icon's state safely from the Swing event queue

class DelayedIconChange extends Thread
{
  private JLabel	label_;
  private ImageIcon	icon_state_;

  /// Constructor
  public DelayedIconChange(JLabel label, ImageIcon icon_state)
  {
    label_ = label;
    icon_state_ = icon_state;
  }

  /// What gets done in this thread
  public void run()
  {
    label_.setIcon(icon_state_);
  }
}
