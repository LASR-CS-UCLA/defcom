/*------------------------------------------------------------------------
 * UseDirective.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: UseDirective.java,v 1.1 2003/11/18 21:31:35 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/org/aero/JFLAPPS/example/UseDirective.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Tue Jun  3 02:29:54 2003
 * @ingroup jni_impl
 * 
 * @brief Forwarding directive selection class
 */

package edu.ucla.cs.defcom.defcom_flapps;

import org.aero.JFLAPPS.DefForwDirective;
import org.aero.JFLAPPS.LeastLoadForwDirective;
import org.aero.JFLAPPS.PropLoadForwDirective;
import org.aero.JFLAPPS.LeastLatencyForwDirective;
import org.aero.JFLAPPS.PropLatencyForwDirective;
import org.aero.JFLAPPS.PropLoadLatencyForwDirective;
import org.aero.JFLAPPS.BcastForwDirective;

import org.aero.JFLAPPS.Base.ForwDirective;

/**
 * Forwarding directive selection class.
 */
public class UseDirective
{
  /// Use "shortest path" default forwarding
  public static final int	DEFAULT_DIRECTIVE = 0;
  /// Use least load forwarding
  public static final int	LEAST_LOAD = 1;
  /// Use proportional load forwarding
  public static final int	PROP_LOAD = 2;
  /// Use least latency forwarding
  public static final int	LEAST_LATENCY = 3;
  /// Use proportional latency forwarding
  public static final int	PROP_LATENCY = 4;
  /// Use proportional load/latency forwarding
  public static final int	PROP_LOADLAT = 5;
  /// Use broadcast forwarding
  public static final int	BROADCAST = 6;

  /// The currently selected directive
  static int			selected_directive = DEFAULT_DIRECTIVE;

  /// Set the current directive
  public static void setDirective(int directive)
  {
    selected_directive = directive;
  }

  /// Get the current directive
  public final static int getDirective()
  {
    return selected_directive;
  }

  /**
   * Return a forwarding directive given the currently selected
   * directive.
   */
  public static ForwDirective directive(String context)
  {
    ForwDirective	directive;

    directive = null;

    switch (selected_directive) {
    case DEFAULT_DIRECTIVE:
      directive = new DefForwDirective(context);
      break;

    case LEAST_LOAD:
      directive = new LeastLoadForwDirective(context);
      break;

    case PROP_LOAD:
      directive = new PropLoadForwDirective(context);
      break;

    case LEAST_LATENCY:
      directive = new LeastLatencyForwDirective(context);
      break;

    case PROP_LATENCY:
      directive = new PropLatencyForwDirective(context);
      break;

    case PROP_LOADLAT:
      directive = new PropLoadLatencyForwDirective(context);
      break;

    case BROADCAST:
      directive = new BcastForwDirective(context);
      break;
    }

    return directive;
  }
}
