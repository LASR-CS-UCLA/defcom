/*------------------------------------------------------------------------
 * InetNetIntfFactory.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: DemoInetNetIntfFactory.java,v 1.1 2003/11/18 21:31:35 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/InetNetIntfFactory.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  Internet protocol FLAPPS NetIntf factory class
 */

package edu.ucla.cs.defcom.defcom_flapps;

import java.net.DatagramSocket;
import java.net.InetAddress;

import org.aero.JFLAPPS.*;

import org.aero.JFLAPPS.Base.Layer;
import org.aero.JFLAPPS.Base.NetIntf;
import org.aero.JFLAPPS.Base.MsgLogger;
import org.aero.JFLAPPS.Base.FrameNetIntf;

import org.aero.JFLAPPS.Inet.InetNetIntfFactory;

/// DemoInetNetIntf FLAPPS peer network interface factory
/**
 * @ingroup jni_impl
 */
public class DemoInetNetIntfFactory
    extends InetNetIntfFactory
{
  /// Default constructor

  public DemoInetNetIntfFactory()
  {
    super();
    setDefDebug(DemoProperties.getLongOption(DemoProperties.INETNETINTF_DEF_DEBUG));
  }

  /// Create a new FLAPPS FrameNetIntf (InetNetIntf) peer network interface
  /**
   * This method should simply create the new underlying (and
   * specialized) derived class, leaving other parts of initialization
   * until later.
   *
   * @note
   * This method is upcalled from C++, so trying to get around it with
   * more specialized versions isn't going to work.
   */
  public NetIntf create(Layer layer)
  {
    DemoInetNetIntf	retval;

    retval = new DemoInetNetIntf(layer, this);
    setIntfDebug(retval);
    retval.setLogger(getLogger());

    return retval;
  }

  /// Restore a FLAPPPS FrameNetIntf (InetNetIntf) peer network interface
  public NetIntf restore_intf_create(Layer layer, int intf_id)
  {
    DemoInetNetIntf	retval;

    retval = new DemoInetNetIntf(layer, this, intf_id);
    setIntfDebug(retval);
    retval.setLogger(getLogger());

    return retval;
  }

  /// Dispose of a FLAPPS NetIntf
  /**
   * Does nothing. Java does garbage collection
   */
  public void dispose(NetIntf intf)
  {
    // intf.delete();
  }

  /// Query and match factory name
  /**
   * @param name Peer network interface factory name
   * @return true if \a name case-insensitively matches
   * "DemoInetNetIntf", "demo_inet_intf" or "DemoInetIntf"
   *
   * This method is upcalled from the FLAPPS C++ code to query and
   * match the peer network interface's factory to its name. In this
   * class, the name is either "DemoInetNetIntf", "demo_inet_intf" or
   * "DemoInetIntf".
   */
  public boolean factory_name(String name)
  {
    return (name.equalsIgnoreCase("DemoInetNetIntf") || name.equalsIgnoreCase("demo_inet_intf")
	    || name.equalsIgnoreCase("DemoInetIntf"));
  }
}
