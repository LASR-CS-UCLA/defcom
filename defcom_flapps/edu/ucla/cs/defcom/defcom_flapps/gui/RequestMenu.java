/*------------------------------------------------------------------------
 * RequestMenu.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: RequestMenu.java,v 1.1 2003/11/18 21:31:36 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/RequestMenu.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  Request submenu's action methods
 */

package edu.ucla.cs.defcom.defcom_flapps.gui;

import java.awt.*;
import java.awt.event.*;
import javax.swing.*;

import org.aero.JFLAPPS.*;

import edu.ucla.cs.defcom.defcom_flapps.Demo;
import edu.ucla.cs.defcom.defcom_flapps.DemoService;
import edu.ucla.cs.defcom.defcom_flapps.DemoGUI;

/**
 * Request menu's action methods class
 * @ingroup jni_impl
 *
 * I'm finding it's easier to encapsulate action methods into a single class,
 * as opposed to writing anonymous class bodies that make the Java source
 * massively huge.
 */

public class RequestMenu
  extends JMenu
{
  DemoGUI		parent_;

  public RequestMenu(DemoGUI parent)
  {
    super("Request");

    // Send request menu item

    JMenuItem		item;

    item = new JMenuItem("Send");
    item.setMnemonic((int) 'S');
    item.addActionListener(new RequestSend(parent));
    add(item);

    item = new JMenuItem("Directive");
    item.setMnemonic((int) 'D');
    item.addActionListener(new RequestDirective(parent));
    add(item);
  }
}
