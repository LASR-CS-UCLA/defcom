/*------------------------------------------------------------------------
 * InetNetIntf.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: DemoInetNetIntf.java,v 1.1 2003/11/18 21:31:35 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/InetNetIntf.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  Internet protocol FLAPPS NetIntf class
 */

package edu.ucla.cs.defcom.defcom_flapps;

import java.net.DatagramSocket;
import java.net.DatagramPacket;
import java.net.Socket;
import java.net.InetAddress;

import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.io.BufferedInputStream;
import java.io.ByteArrayOutputStream;

import java.util.LinkedList;

import org.aero.JFLAPPS.*;

import org.aero.JFLAPPS.Base.Layer;
import org.aero.JFLAPPS.Base.Service;
import org.aero.JFLAPPS.Base.NetIntf;
import org.aero.JFLAPPS.Base.NetIntfFactory;
import org.aero.JFLAPPS.Base.MsgLogger;
import org.aero.JFLAPPS.Base.PeerAddress;
import org.aero.JFLAPPS.Base.ForwardToken;
import org.aero.JFLAPPS.Base.app_data_tag;

import org.aero.JFLAPPS.Inet.*;

/// DemoGUI-cognizant version of InetNetIntf
/**
 * @ingroup jni_impl
 */

public class DemoInetNetIntf
  extends InetNetIntf
{
  /// Interface panel item object
  /**
   * This is the GUI object that "blinks"
   */
  IntfPanelItem		intf_panel_;

  /// Public default constructor
  public DemoInetNetIntf(Layer layer, NetIntfFactory factory)
  {
    super(layer, factory);
  }

  /// Restore constructor
  /**
   * This is not used in the FLAPPS demo code. In fact, this method
   * only really exists for the ns-2 simulator, where restoring
   * interfaces in a particular order with the same interface
   * identifier is necessary. Not normally used in practice.
   */
  public DemoInetNetIntf(Layer layer, NetIntfFactory factory, int intf_id)
  {
    super(layer, factory, intf_id);
  }

  /// Destructor
  protected void finalize()
  {
    super.finalize();
  }

  /// Set the interface panel item object
  public void setIntfPanelItem(IntfPanelItem panel_item)
  {
    intf_panel_ = panel_item;
  }

  /// Send a chunk of routing data
  /**
   * This method is where FLAPPS sends a chunk of routing data.
   */
  public synchronized void send_routechunk(byte[] chunk)
  {
    if (intf_panel_ != null) {
      intf_panel_.routeSendActivity(true);
    }

    super.send_routechunk(chunk);

    if (intf_panel_ != null) {
      intf_panel_.routeSendActivity(false);
    }
  }

  /// Receive a routing update chunk
  public synchronized void recv_routechunk(PeerAddress addr, byte[] chunk)
  {
    if (intf_panel_ != null)
      intf_panel_.routeRecvActivity(true);

    super.recv_routechunk(addr, chunk);

    if (intf_panel_ != null)
      intf_panel_.routeRecvActivity(false);
  }

  /// Send application data
  /**
   * This is the method where FLAPPS sends the application's data. It is
   * invoked by FLAPPS::ForwardToken::send_appdata(). This method tells the
   * forwarding token to output a forwarding header, then tells the application
   * data structure to serialize itself.
   */
  public synchronized void send_appdata(Service service, ForwardToken out_token, app_data_tag app_data, int hdr_type,
					behavior_forw_data forw_data)
  {
    if (intf_panel_ != null)
      intf_panel_.requestSendActivity(true);

    super.send_appdata(service, out_token, app_data, hdr_type, forw_data);

    if (intf_panel_ != null)
      intf_panel_.requestSendActivity(false);
  }

  public synchronized void recv_appdata(XApplicationForwToken token, ByteArrayInputAdaptor byte_feed)
  {
    MsgLogger		logger = getLogger();

    if (intf_panel_ != null)
      intf_panel_.requestRecvActivity(true);

    int			header_type = token.header_type();
    Service		service = token.service();

    if (header_type == ForwardHeaderType.APP_REQUEST) {
      // Read the request, hand off to the Service object

      DemoAppData		demo_app_data = new DemoAppData();

      synchronized (FInterlock.lockobj) {
	demo_app_data.unserialize(byte_feed);
	service.recv_request(token, demo_app_data);
      }
    } else if (header_type == ForwardHeaderType.REPLY_HEADER) {
      // Read the reply, hand off to the Service object

      DemoAppData		demo_app_data = new DemoAppData();

      synchronized (FInterlock.lockobj) {
	demo_app_data.unserialize(byte_feed);
	service.recv_reply(token, demo_app_data);
      }
    } else if (header_type == ForwardHeaderType.ERROR_HEADER) {

      DemoErrorData	err_data = new DemoErrorData();

      synchronized (FInterlock.lockobj) {
	err_data.unserialize(byte_feed);
	service.recv_error(token, err_data);
      }
    }

    if (intf_panel_ != null)
      intf_panel_.requestRecvActivity(false);
  }
}
