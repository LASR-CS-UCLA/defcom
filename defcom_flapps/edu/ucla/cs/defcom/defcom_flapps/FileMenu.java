/*------------------------------------------------------------------------
 * FileMenu.java
 *
 * (c) 2000-2002 Scott Michel and The Aerospace Corporation
 * All Rights Reserved.
 *
 * Licensing of this source code is not yet determined. Copying,
 * publication, or redistribution in any form is strictly prohibited.
 *
 * $Id: FileMenu.java,v 1.1 2003/11/18 21:31:35 vishwa Exp $
 *----------------------------------------------------------------------*/
/**
 * @file   FileMenu.java
 * @author Scott Michel <scottm@cs.ucla.edu>
 * @date   Fri Dec 20 11:49:55 2002
 *  
 * @brief  The FLAPPS Demo application's "File" menu
*/

package edu.ucla.cs.defcom.defcom_flapps;

import java.util.Vector;

import java.awt.*;
import java.awt.event.*;
import java.awt.print.*;
import javax.swing.*;
import javax.swing.text.*;

/// FLAPPS Demo application's "File" menu
public class FileMenu
  extends JMenu
{
  /// DemoGUI container object
  DemoGUI		demo_gui_ = null;

  /// Printer page format object
  PageFormat		printer_page_format_ = null;

  /// The default constructor
  /**
   * This constructor adds the "File" menu's items and uses local
   * classes to handle each item's action.
   */
  public FileMenu(DemoGUI demo_gui)
  {
    super("File");
    setMnemonic((int) 'F');

    demo_gui_ = demo_gui;

    // The default page format is whatever the AWT default for
    // platform is:

    PrinterJob		print_job;

    print_job = PrinterJob.getPrinterJob();
    printer_page_format_ = print_job.defaultPage();

    // Add the menu items:

    JMenuItem		clear_log;

    clear_log = new JMenuItem("Clear Log", (int) 'C');
    clear_log.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev)
	{
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    JTextArea	msg_area;
	    
	    msg_area = demo_gui_.getMsgTextArea();
	    msg_area.setText("");
	  }
	}
      });

    JMenuItem		print_log;

    print_log = new JMenuItem("Print Log", (int) 'P');
    print_log.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev)
	{
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    LogJTextAreaPrintable	log_printable;
	    PrinterJob			prnJob;
	    PageFormat			page_format;

	    prnJob = PrinterJob.getPrinterJob();
	    log_printable = new LogJTextAreaPrintable(demo_gui_.getMsgTextArea(), printer_page_format_);

	    prnJob.setPrintable(log_printable);
	    if (prnJob.printDialog()) {
	      try {
		prnJob.print();
	      }

	      catch (PrinterException exc) {
		String		message;

		message = "Printer exception caught:" + System.getProperty("line.separator") + exc.toString();
		JOptionPane.showMessageDialog(demo_gui_, message, "File>Print Log", JOptionPane.ERROR_MESSAGE);
	      }
	    }
	  }
	}
      });

    JMenuItem		page_format;

    page_format = new JMenuItem("Page Format", (int) 'F');
    page_format.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev)
	{
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED)
	    pageSetup();
	}
      });

    JMenuItem		file_quit;

    file_quit = new JMenuItem("Quit", (int) 'Q');
    file_quit.addActionListener(new ActionListener()
      {
	public void actionPerformed(ActionEvent ev)
	{
	  if (ev.getID() == ActionEvent.ACTION_PERFORMED) {
	    demo_gui_.getDemoObject().setTerminate(true);
	  }
	}
      });

    add(clear_log);
    add(print_log);
    addSeparator();
    add(page_format);
    addSeparator();
    add(file_quit);
  }

  //----------------------------------------------------------------------

  public void pageSetup()
  {
    PrinterJob	print_job;

    print_job = PrinterJob.getPrinterJob();
    printer_page_format_ = print_job.pageDialog(printer_page_format_);
  }

  //----------------------------------------------------------------------
  /// Log JTextArea printable object
  class LogJTextAreaPrintable
    implements Pageable, Printable
  {
    /// Page format object
    PageFormat		page_format_;
    /// Number of pages
    int			n_pages;
    /// Font used for output
    Font		page_font_;
    /// Vector of pages
    Vector		pages_;
    /// Baseline font metric
    int			baseline_;
    /// Line spacing
    int			linespacing_;

    /// Output font family 
    public final static String	FONT_FAMILY = "Monospaced";
    /// Output font size
    public final static int	FONT_SIZE = 8;
    /// Output font style
    public final static int	FONT_STYLE = Font.PLAIN;
    /// Output line spacing (approx)
    public final static float	LINE_SPACING = 1.1f;
    /// Tab spacing
    public final static String	TAB_SPACES = "                                                                ";

    /// Log text area, page format constructor
    public LogJTextAreaPrintable(JTextArea log_text, PageFormat page_format)
    {
      page_format_ = page_format;
      
      // Reformat the log text:

      page_font_ = new Font(FONT_FAMILY, FONT_STYLE, FONT_SIZE);

      FontMetrics	fm = log_text.getFontMetrics(page_font_);
      int		char_width = fm.charWidth('n');      

      int		lines_per_page, page_width;

      linespacing_ = (int) (FONT_SIZE * LINE_SPACING);
      lines_per_page = (int) Math.floor(page_format.getImageableHeight() / linespacing_);
      page_width = (int) Math.floor(page_format.getImageableWidth() / char_width);
      baseline_ = fm.getAscent();

      // System.out.println("page_width = " + page_width);
      // System.out.println("lines per page = " + lines_per_page);

      pages_ = new Vector();

      synchronized(log_text) {
	Vector		page;
	int		page_line;
	int		tab_stop;

	page = new Vector();
	page_line = 0;
	tab_stop = log_text.getTabSize();

	// System.out.println("log_text.getLineCount() = " + log_text.getLineCount());

	for (int line = 0; line < log_text.getLineCount(); ++line) {
	  int		l_start, l_end, l_len;
	  int		tab_index;

	  try {
	    l_start = log_text.getLineStartOffset(line);
	    l_end = log_text.getLineEndOffset(line);
	    l_len = l_end - l_start;

	    String		line_str = log_text.getText(l_start, l_len);
	    StringBuffer	line_text = new StringBuffer();
	    int			curpos, curend;

	    if ((curpos = line_str.indexOf(System.getProperty("line.separator"))) != -1)
	      line_str = line_str.substring(0, curpos);

	    if ((tab_index = line_str.indexOf('\t')) != -1) {
	      // Perform tab expansion

	      curpos = 0;
	      while (tab_index > 0) {
		line_text.append(line_str.substring(curpos, tab_index -1));
		curpos = ++tab_index;
		line_text.append(TAB_SPACES.substring(0, (tab_stop - (tab_index % tab_stop) + 1)));
		tab_index = line_str.indexOf('\t', curpos);
	      }

	      if (curpos < line_str.length())
		line_text.append(line_str.substring(curpos, line_str.length() - 1));
	    } else
	      line_text.append(line_str);

	    // System.out.println("line text = '" + line_text.toString() + "'");

	    if (line_text.length() > page_width) {
	      curpos = 0;
	      curend = curpos + page_width;

	      while (curpos < line_text.length()) {
		++page_line;
		if (page_line >= lines_per_page) {
		  pages_.add(page);
		  page = new Vector();
		  page_line = 0;
		}

		page.add(line_text.substring(curpos, curend));
		curpos = ++curend;
		curend += page_width;
		if (curend > line_text.length())
		  curend = line_text.length();
	      }
	    } else {
	      ++page_line;
	      if (page_line >= lines_per_page) {
		pages_.add(page);
		page = new Vector();
		page_line = 0;
	      }

	      // System.out.println("Adding '" + line_text.toString() + "'");
	      page.add(line_text.toString());
	    }
	  }

	  catch (BadLocationException exc) {
	    System.out.println("BadLocationException caught.");
	  }
	}

	// Last page

	pages_.add(page);
      }

      n_pages = pages_.size() - 1;
    }

    /// Return number of pages
    public int getNumberOfPages()
    {
      return n_pages;
    }

    /// Return the page format for a given page
    /**
     * @note
     *
     * The page format doesn't ever change.
     */
    public PageFormat getPageFormat(int pagenum)
    {
      return page_format_;
    }

    /// Get the Printable object
    /**
     * @note
     *
     * This class implements the Printable interface.
     */
    public Printable getPrintable(int pagenum)
    {
      return this;
    }

    /// The Printable interface method
    public int print(Graphics g, PageFormat format, int pagenum)
    {
      if (pagenum < 0 || pagenum > n_pages)
	return NO_SUCH_PAGE;

      // Initialize page to white (apparently this is a hack around
      // platform implementation bugs):

      g.setColor(Color.white);
      g.fillRect((int) format.getImageableX(), (int) format.getImageableY(),
		 (int) format.getImageableWidth(),
		 (int) format.getImageableHeight());

      // Now off to printing this page
      g.setFont(page_font_);
      g.setColor(Color.black);

      Vector	page = (Vector) pages_.elementAt(pagenum);
      int	x0, y0;

      x0 = (int) format.getImageableX();
      y0 = (int) format.getImageableY() + baseline_;

      for (int i = 0; i < page.size(); ++i) {
	g.drawString((String) page.elementAt(i), x0, y0);
	y0 += linespacing_;
      }

      return PAGE_EXISTS;
    }
  }
}
