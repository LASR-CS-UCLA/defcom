/*------------------------------------------------------------------------
 * DemoAppData.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: DemoAppData.java,v 1.1 2003/11/18 21:31:35 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/DemoAppData.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  Demo application data
 */

package edu.ucla.cs.defcom.defcom_flapps;

import java.io.ByteArrayInputStream;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import java.io.UnsupportedEncodingException;

import java.util.Random;

import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;

import org.aero.JFLAPPS.ByteArrayOutputAdaptor;
import org.aero.JFLAPPS.ByteArrayInputAdaptor;

import org.aero.JFLAPPS.Base.app_data_tag;
import org.aero.JFLAPPS.Base.OutputAdaptor;
import org.aero.JFLAPPS.Base.InputAdaptor;

import edu.ucla.cs.defcom.defcom_flapps.DemoReqId;

/**
 * Demo application data
 * @ingroup jni_impl
 */

public class DemoAppData
  extends app_data_tag
{
  /// Request identifier
  /**
   * This is the MD5 checksum calculated from the msg_ field and the
   * system date when the message was sent.
   */
  DemoReqId		req_id_;

  /// Request flags
  int			req_flags_;

  /// Data we pass from one peer to another.
  String		msg_;

  /// Valid request flag
  /**
   * unserialize() cannot throw an exception, so this is how
   * DemoService determines whether or not the request read was a
   * valid request, didn't encounter IOException.
   */
  boolean		valid_req_;

  /// Message digest calculator
  static MessageDigest	digest_ = null;

  /// Entropy pool that generates identifiers
  static Random			entropy_ = null;

  /// Request flag base
  static final int	FLAG_BASE = 1;

  /// Request (vs reply) flag
  public static final int REQUEST_FLAG = (FLAG_BASE << 0);

  /// Reply flag
  public static final int REPLY_FLAG = (FLAG_BASE << 1);

  /// Default constructor
  public DemoAppData()
  {
    req_id_ = null;
    req_flags_ = REQUEST_FLAG;	// By default, all requests are requests
    msg_ = null;
    valid_req_ = true;		// All requests are valid, by default.
  }

  /// User supplied message constructor
  public DemoAppData(String msg)
  {
    req_id_ = null;
    req_flags_ = REQUEST_FLAG;	// By default, all requests are requests
    msg_ = msg;
    valid_req_ = true;		// All requests are valid, by default.
  }

  /// Get the message string
  public String getMessage()
  {
    return msg_;
  }

  /// Get the request identifier
  public DemoReqId getRequestId()
  {
    return req_id_;
  }

  /// Set the reply flag
  public void setReplyFlag()
  {
    req_flags_ &= ~REQUEST_FLAG;
    req_flags_ |= REPLY_FLAG;
  }

  /// Get the request flags
  public int getRequestFlags()
  {
    return req_flags_;
  }

  /// Application data length method
  public long appdata_length()
  {
    if (req_id_ == null) {
      // Update the MD5 digest
      try {
	byte[]		salt = new byte[16];
	byte[]		msg_bytes = msg_.getBytes("UTF8");

	// Compute request ID

	entropy_.nextBytes(salt);

	digest_.reset();
	digest_.update(salt);
	digest_.update(msg_bytes);
	req_id_ = new DemoReqId(digest_.digest());
      }

      catch (UnsupportedEncodingException exc) {
	return 0;
      }
    }

    //--------------------------------------------------------------------
    // message length + 2, request id length + 1, request flags length
    //
    // DataOutputStream tacks a 2-byte length to the front of the msg_
    // string.
    //--------------------------------------------------------------------
    return (msg_.length() + 2) + req_id_.getByteArray().length + 1 + 4;
  }

  /// Serialize Demo data to a generic output feed
  /**
   * This method merely casts out_feed to ByteArray_output_feed, the more
   * specific method.
   */
  public boolean serialize(OutputAdaptor out_feed)
  {
    ByteArrayOutputAdaptor      byte_feed = (ByteArrayOutputAdaptor) out_feed;

    if (byte_feed != null) {
      return serialize(byte_feed);
    } else {
      System.out.println("DemoAppData.serialize(): byte_feed == null");
      System.out.println("out_feed = " + out_feed);
      return false;
    }
  }

  /// Serialize Demo data to an InetNetIntf output feed
  public boolean serialize(ByteArrayOutputAdaptor byte_feed)
  {
    try {
      DataOutputStream	data_stream = new DataOutputStream(byte_feed.getOutputStream());
      byte[]		req_id_bytes = req_id_.getByteArray();
      
      data_stream.writeByte((byte) req_id_bytes.length);
      data_stream.write(req_id_bytes, 0, req_id_bytes.length);
      data_stream.writeInt(req_flags_);
      data_stream.writeUTF(msg_);
      return true;
    }

    catch (UnsupportedEncodingException encode_exc) {
      System.out.println("DemoAppData.serialize(): " + encode_exc);
      return false;
    }

    catch (IOException io_exc) {
      // What shall we actually do with this exception? For now, yap about it.

      System.out.println("DemoAppData.serialize(): " + io_exc);
      return false;
    }
  }

  /// Unserialize Demo data from a generic input feed
  public boolean unserialize(InputAdaptor in_feed)
  {
    ByteArrayInputAdaptor       byte_feed = (ByteArrayInputAdaptor) in_feed;

    if (byte_feed != null) {
      return unserialize(byte_feed);
    } else {
      System.out.println("DemoAppData.unserialize(): byte_feed == null");
      System.out.println("in_feed = " + in_feed);
      return false;
    }
  }

  /// Unserialize Demo data from a ByteArray_input_feed
  public boolean unserialize(ByteArrayInputAdaptor byte_feed)
  {
    ByteArrayInputStream	byte_stream = byte_feed.getRecvStream();
    DataInputStream		data_stream = new DataInputStream(byte_stream);

    // MAGIC: MD5 digests are 16 bytes in size...

    try {
      byte			id_len = data_stream.readByte();
      byte[]			req_id_bytes = new byte[id_len];

      data_stream.readFully(req_id_bytes);
      req_id_ = new DemoReqId(req_id_bytes);
      req_flags_ = data_stream.readInt();
      msg_ = data_stream.readUTF();
      valid_req_ = true;
    }

    catch (IOException exc) {
      valid_req_ = false;
    }

    return valid_req_;
  }

  /// Static initializer
  /**
   * Initializes the MD5 digest object and entropy pool
   */
  static {
    try {
      digest_ = MessageDigest.getInstance("MD5");
      entropy_ = new Random(System.currentTimeMillis());
    }

    catch (NoSuchAlgorithmException exc) {
      System.out.println("MD5 Message Digests not supported. Exiting.");
      System.exit(1);
    }
  }
}
