/*------------------------------------------------------------------------
 * ServiceMenu.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: ServiceMenu.java,v 1.1 2003/11/18 21:31:35 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/DemoMenu.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  FLAPPS Demo GUI's menu bar
 */

package edu.ucla.cs.defcom.defcom_flapps;

import java.awt.*;
import java.awt.event.*;
import javax.swing.*;

import org.aero.JFLAPPS.*;

import org.aero.JFLAPPS.Base.Service;
import org.aero.JFLAPPS.Base.MsgLogger;
import org.aero.JFLAPPS.Base.NSpaceChain;

/// GUI's "Service" menu
/**
 * @ingroup jni_impl
 */
public class ServiceMenu extends JMenu
{
  DemoGUI	demo_gui_ = null;

  /// Default constructor
  public ServiceMenu(DemoGUI demo_gui)
  {
    super("Service");
    setMnemonic((int) 'S');

    demo_gui_ = demo_gui;

    // Submenu items:

    JMenuItem		static_route = new JMenuItem("Add Static Route", (int) 'S');

    static_route.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED)
	    actionStaticRoute();
	}
      });

    JMenuItem		add_resource = new JMenuItem("Add Resource", (int) 'R');

    add_resource.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    actionAddResource();
	  }
	}
      });

    JMenuItem		add_alias = new JMenuItem("Add Alias", (int) 'L');

    add_alias.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev) {
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    actionAddAlias();
	  }
	}
      });

    add(add_resource);
    add(static_route);
    add(add_alias);
  }

  //------------------------------------------------------------------------
  /// "Add Static Route" action method
  public void actionStaticRoute()
  {
    StaticRouteDialog	sr_dlg = new StaticRouteDialog(demo_gui_);
    Demo		demo = demo_gui_.getDemoObject();
    DemoService		demo_svc = demo.getDemoService();
    MsgLogger		logger = demo.getLogger();

    sr_dlg.resetDialog(demo_svc.getDelimeter(), demo_svc.getWildcard());
    sr_dlg.show();

    if (sr_dlg.getStatus()) {
      String		delim = sr_dlg.getDelimeterString();
      String		wcard = sr_dlg.getWildcardString();

      if (!delim.equals(demo_svc.getDelimeter())) {
	demo_svc.setDelimeter(delim);
      }

      if (!wcard.equals(demo_svc.getWildcard())) {
	demo_svc.setWildcard(wcard);
      }

      NSpaceChain	decomp_name = demo_svc.decompose(sr_dlg.getResourceNameString());
      String		status_msg, decomp_str;

      decomp_str = decomp_name.toString();
      status_msg = decomp_str;
      logger.logmsg("Decomposition yields " + decomp_str);

      if (demo.insert_static(demo_svc, decomp_name, Service.default_context)) {
	status_msg = status_msg + " inserted.";
      } else
	status_msg = status_msg + " not inserted.";

      logger.logmsg(status_msg);

      // Allow Java GC to reap the decomposed name
      // decomp_name.delete();
    }
  }

  //------------------------------------------------------------------------
  /// "Add Resource" action method
  public void actionAddResource()
  {
    Demo		demo = demo_gui_.getDemoObject();
    DemoService		demo_svc = demo.getDemoService();

    JPanel		fields;
    JLabel		delim_field, wcard_field;
    JTextField		resname_field;
    GridBagConstraints	gcon;

    fields = new JPanel();
    fields.setLayout(new GridBagLayout());

    gcon = new GridBagConstraints(0, 0, 1, 1, 0.0, 0.0, GridBagConstraints.WEST, GridBagConstraints.NONE,
				  new Insets(1, 1, 1, 1), 0, 0);
    fields.add(new JLabel("Delimeter", SwingConstants.LEFT), gcon);

    delim_field = new JLabel(demo_svc.getDelimeter());
    gcon = new GridBagConstraints(GridBagConstraints.RELATIVE, 0, 1, 1, 0.0, 0.0, GridBagConstraints.WEST,
				  GridBagConstraints.NONE, new Insets(1, 1, 1, 1), 0, 0);
    fields.add(delim_field, gcon);

    gcon = new GridBagConstraints(0, 1, 1, 1, 0.0, 0.0, GridBagConstraints.WEST, GridBagConstraints.NONE,
				  new Insets(1, 1, 1, 1), 0, 0);
    fields.add(new JLabel("Wildcard", SwingConstants.LEFT), gcon);

    wcard_field = new JLabel(demo_svc.getWildcard());
    gcon = new GridBagConstraints(GridBagConstraints.RELATIVE, 1, 1, 1, 0.0, 0.0, GridBagConstraints.WEST,
				  GridBagConstraints.NONE, new Insets(1, 1, 1, 1), 0, 0);
    fields.add(wcard_field, gcon);

    gcon = new GridBagConstraints(0, 2, 1, 1, 0.0, 0.0, GridBagConstraints.WEST, GridBagConstraints.NONE,
				  new Insets(1, 1, 1, 1), 0, 0);

    fields.add(new JLabel("Resource Name"), gcon);

    resname_field = new JTextField(20);
    gcon = new GridBagConstraints(GridBagConstraints.RELATIVE, 2, GridBagConstraints.REMAINDER, 1, 0.0, 0.0,
				  GridBagConstraints.WEST, GridBagConstraints.NONE, new Insets(1, 1, 1, 1), 0, 0);
    fields.add(resname_field, gcon);

    int			result;

    result = JOptionPane.showConfirmDialog(demo_gui_, fields, "New Local Resource", JOptionPane.OK_CANCEL_OPTION,
					   JOptionPane.PLAIN_MESSAGE);

    if (result == JOptionPane.OK_OPTION) {
      NSpaceChain	decomp_name = null;

      try {
	decomp_name = demo_svc.decompose(resname_field.getText());
	demo_svc.addResource(decomp_name);
      }

      catch (no_wildcard exc) {
	JOptionPane.showMessageDialog(demo_gui_, "Wildcards not permitted in resource names", "Error",
				      JOptionPane.ERROR_MESSAGE);
      }

      finally {
	if (decomp_name != null) {
	  // decomp_name.delete();
	}
      }
    }
  }

  //------------------------------------------------------------------------
  /// Add an alias for an existing resource name
  public void actionAddAlias()
  {
    JPanel		fields;
    JTextField		existing_resname, alias_resname;

    String		help_text[] = {
    	"ALIAS rewrites the original resource prefix",
    	"to the alias resource prefix",
    	"",
    	"Example: original 'x.y.*' and alias 'a.b.c.*'",
    	"ALIAS will rewrite request names starting with 'x.y' to 'a.b.c'"
    };

    fields = new JPanel();
    fields.setLayout(new GridLayout(help_text.length + 5, 1));

    int			i;

    for (i = 0; i < help_text.length; ++i)
      fields.add(new JLabel(help_text[i]));

    fields.add(new JLabel(""));

    fields.add(new JLabel("Original resource name or prefix:"));
    existing_resname = new JTextField();
    fields.add(existing_resname);

    fields.add(new JLabel("Alias resource name or prefix:"));
    alias_resname = new JTextField();
    fields.add(alias_resname);

    int			result;

    result = JOptionPane.showConfirmDialog(demo_gui_, fields, "Alias Resource", JOptionPane.OK_CANCEL_OPTION,
					   JOptionPane.PLAIN_MESSAGE);

    if (result == JOptionPane.OK_OPTION) {
      Demo		demo = demo_gui_.getDemoObject();
      DemoService	demo_svc = demo.getDemoService();
      MsgLogger		logger = demo.getLogger();
      NSpaceChain	existing_decomp = null;
      NSpaceChain	alias_decomp = null;

      existing_decomp = demo_svc.decompose(existing_resname.getText());
      alias_decomp = demo_svc.decompose(alias_resname.getText());

      if (AliasProtoCustom.insert_alias(demo, demo_svc, existing_decomp, Service.default_context, alias_decomp,
					Service.default_context)) {
	logger.logmsg("Alias inserted successfully.");
      } else {
	logger.logmsg("Alias not inserted.");
      }

      // existing_decomp.delete();
      // alias_decomp.delete();
    }
  }
}
