# Warning: Make sure that the current directory (".") is in your CLASSPATH
# environment variable
JAVAC = /usr/bin/javac 
JAVAFLAGS = -deprecation

GCC = gcc

CFLAGS = -g -c -Wall 

COMPILE.c=$(GCC) $(CFLAGS)

SRCS =  Node.java Edge.java Sniff.java IPAddress.java ScenFrame.java \
	TrackingFrame.java TrackPanel.java SummaryFrame.java \
	GraphSummaryFrame.java SummaryPanel.java  Peer.java \
	Animation.java DDoSPanel.java Graph.java Main.java 

JAVAC.java = $(JAVAC) $(JAVAFLAGS)

OBJS = $(SRCS:.java=.class)

ALL:	$(OBJS) sendmsg qfc qfs

sendmsg: FORCE
	gcc -o sendmsg sendmsg.c

qfc: FORCE
	gcc -o qfc quick_fix_client.c

qfs: FORCE
	gcc -o qfs quick_fix_server.c


.SUFFIXES: .java .class .c .o

.java.class: 
	$(JAVAC.java) $<

clean: FORCE
	$(RM) *.class *.o core*

FORCE:

depend:
	makedepend -- $(SRCS) 
# DO NOT DELETE THIS LINE -- mkdep uses it.	


