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

OBJS = application/exchange_stamps.o application/defcom_net.o

LIBS = -lcrypto -lpcap -lnsl -lpthread -lm

ALL = kernel application stampex

all: $(ALL)

stampex: FORCE 
	$(GCC) -o stampex $(OBJS) $(LIBS) 

kernel: FORCE
	cd kernel; make

application: FORCE
	cd application; make

clean: FORCE
	$(RM) core stampex 
	cd kernel; make clean
	cd application; make clean

install:
	[ -d $(MODDIR) ] || \
	    (mkdir -p $(MODDIR); chmod 755 $(MODDIR))
	$(INSTALL_PROGRAM) kernel/stamp.o $(MODDIR)/stamp.o
	[ -d $(PREFIX) ] || \
	    (mkdir -p $(PREFIX); chmod 755 $(PREFIX))
	$(INSTALL_PROGRAM) stampex $(PREFIX)/stampex

FORCE:

depend:
	cd kernel; make depend
	cd application; make depend

# DO NOT DELETE THIS LINE -- mkdep uses it.

