.SUFFIXES: .c .o

# CUSTOMIZE THIS

GCC = gcc

# Pathname of directory to install binary
PREFIX = /usr/bin
# Pathname of directory to install the man page
MANDIR = /usr/man/man1
# Pathname of directory to install kernel module
MODDIR = /lib/modules/2.4.9/kernel/net/ipv4/netfilter

# END CUSTOMIZE

INSTALL = /usr/bin/install -c
INSTALL_PROGRAM = ${INSTALL}
INSTALL_DATA = ${INSTALL} -m 644

OBJS = application/pushback.o application/simple_net.o

LIBS = -lcrypto -lpcap -lnsl -lpthread -lm

ALL = kernel application pushback_app

all: $(ALL)

pushback_app: FORCE
	$(GCC) -o pushback_app $(OBJS) $(LIBS) 

kernel: FORCE
	cd kernel; make

application: FORCE
	cd application; make

clean: FORCE
	$(RM) core pushback_app 
	cd kernel; make clean
	cd application; make clean

install:
	[ -d $(MODDIR) ] || \
	    (mkdir -p $(MODDIR); chmod 755 $(MODDIR))
	$(INSTALL_PROGRAM) kernel/accmod.o $(MODDIR)/acc.o
	[ -d $(PREFIX) ] || \
	    (mkdir -p $(PREFIX); chmod 755 $(PREFIX))
	$(INSTALL_PROGRAM) pushback_app $(PREFIX)/pushback_app

FORCE:

depend:
	cd kernel; make depend
	cd application; make depend

# DO NOT DELETE THIS LINE -- mkdep uses it.

