/*------------------------------------------------------------------------
 * PaneLogger.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: PaneLogger.java,v 1.1 2003/11/18 21:31:35 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   jni/example/PaneLogger.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Sun May 26 22:57:39 2002
 * @ingroup jni_impl
 * 
 * @brief  Swing pane logger for FLAPPS messages
 */

package edu.ucla.cs.defcom.defcom_flapps;

import java.util.LinkedList;

import java.lang.reflect.InvocationTargetException;
import javax.swing.JTextArea;
import javax.swing.SwingUtilities;

import org.aero.JFLAPPS.Base.MsgLogger;

/// Swing text pane logger
/**
 * @ingroup jni_impl
 */

public class PaneLogger extends MsgLogger
{
  /// Message text area
  JTextArea		msg_area_;

  /// Linked list of messages waiting to be printed
  LinkedList		msgs_;

  /// Thread that actually displays the messages
  Runnable		msg_thread_;

  /// End of line string
  static final String	eol_ = System.getProperty("line.separator", "\n");

  /// Default constructor
  public PaneLogger(JTextArea msg_area)
  {
    msg_area_ = msg_area;
    msgs_ = new LinkedList();
    msg_thread_ = null;
  }

  /// Log a message to the text pane
  public synchronized void logmsg(String msg)
  {
    queueMessage(msg);
  }

  /// Continued message output from previous logmsg()
  public synchronized void continue_line(String msg)
  {
    queueMessage(msg);
  }

  /// Put message onto the end of the message queue
  void queueMessage(String msg)
  {
    msgs_.addLast(msg + eol_);

    if (msg_thread_ == null) {
      msg_thread_ = new PaneDelayedMessage();
      SwingUtilities.invokeLater(msg_thread_);
    }
  }

  //----------------------------------------------------------------------

  public void annotate(String ev_type, String ev_data)
  {
    // NOP
  }

  //------------------------------------------------------------------------
  /// Delayed message output object that runs inside the Swing event dispatcher

  class PaneDelayedMessage
    implements Runnable
  {
    /// Constructor
    public PaneDelayedMessage()
    {
    }

    /// What gets done in this thread
    public void run()
    {
      String		msg;

      do {
	msg = null;
	synchronized(msgs_) {
	  if (msgs_.size() > 0)
	    msg = (String) msgs_.removeFirst();
	}

	if (msg != null)
	  msg_area_.append(msg);
      } while (msg != null);

      synchronized(this) {
	msg_thread_ = null;
      }
    }
  }
}
