# Application makefile
.SUFFIXES: .c .o

# GCC: The Venerable GCC C/C++ compiler
# SWIG: The Software Wrapper Interface Generator
# ANT: The Apache Ant build tool

GCC = gcc
SWIG=/home/vishwa/SWIG/swig
ANT=ant

INCLUDE = -I../include/ -I. -I/usr/local/java/include/ -I/usr/local/lib -Iedu/ucla/cs/defcom/stamping_thread 

CFLAGS = -g -c -Wall $(INCLUDE) -D_GNU_SOURCE -fPIC -DPIC

#macro to specify where moved stuff is
STAMP_PKG_DIR=edu/ucla/cs/defcom/stamping_thread

# the KERNEL_COMM_WRAP_C generated from swig
KERNEL_COMM_WRAP_C=generated_code/kernel_comm_wrap.c
KERNEL_COMM_WRAP_OBJ=$(KERNEL_COMM_WRAP_C:.c=.o)
KERNEL_COMM_H=$(STAMP_PKG_DIR)/kernel_comm.h
KERNEL_COMM_C=$(STAMP_PKG_DIR)/kernel_comm.c
KERNEL_COMM_I=$(STAMP_PKG_DIR)/kernel_comm.i

# Generated Java source files:
GENERATED_JAVA_DIR=generated_java/edu/ucla/cs/defcom/defcom

GENERATED_JAVA_SOURCES=$(GENERATED_JAVA_DIR)/childs.java \
	$(GENERATED_JAVA_DIR)/kernel_comm.java \
	$(GENERATED_JAVA_DIR)/kernel_commConstants.java \
	$(GENERATED_JAVA_DIR)/kernel_commJNI.java \
	$(GENERATED_JAVA_DIR)/per_peer_per_victim.java \
	$(GENERATED_JAVA_DIR)/per_victim.java \
	$(GENERATED_JAVA_DIR)/score_t.java \
	$(GENERATED_JAVA_DIR)/stampdev.java

# macro to specify where the useful .java and .class files are
DEFCOM_PKG_CLASSDIR=edu/ucla/cs/defcom/defcom/

# calls gcc to compile it with appropriate flags and includes
COMPILE.c=$(GCC) $(CFLAGS) $(INCLUDE)

TARGET = $(STAMP_PKG_DIR)/libkernel_comm.so
SRCS = $(KERNEL_COMM_C)
OBJS = $(SRCS:.c=.o) $(KERNEL_COMM_WRAP_OBJ)

# this is the main part of the program, if the target is changed, since
# it's on the right and therefore a dependency, the make file goes to the
# TARGET to make changes, ant is run if the target is changed
ALL:	$(TARGET)
	$(ANT)

#gets rid of all extraneous generated files
clean: FORCE
	$(RM) *.o *.so *.class *~ core
	$(RM) generated_java/*.java generated_java/*.class
	$(RM) generated_code/*.c generated_code/*.o
	$(ANT) clean

# now OBJS changes the .c to .o files if the target or library is changed
# so then if there is a change, it executed gcc -shared on the object 
$(TARGET): $(OBJS)
	gcc -shared $(OBJS) -o $(TARGET)

# $(KERNEL_COMM_WRAP_C) is dependent upon kernel_comm.i and kernel_comm.h
# so swig needs to regenerate the kernel_comm.i file if any changes
# are made by its dependents

$(GENERATED_JAVA_SOURCES): $(KERNEL_COMM_WRAP_C)

$(KERNEL_COMM_WRAP_C): $(KERNEL_COMM_C) $(KERNEL_COMM_H) $(KERNEL_COMM_I)
	$(SWIG) -java -outdir $(DEFCOM_PKG_CLASSDIR) -package edu.ucla.cs.defcom.defcom $(INCLUDE) -o $(KERNEL_COMM_WRAP_C) $(KERNEL_COMM_I)

# KERNEL_COMM_WRAP_OBJ is dependent on KERNEL_COMM_WRAP_C if
# this file is changed it compiles the file and outputs it to the same
# name but with a .o suffix. it recompiles the KERNEL_COMM_WRAP_C
$(KERNEL_COMM_WRAP_OBJ): $(KERNEL_COMM_WRAP_C)
	$(COMPILE.c) -o $(KERNEL_COMM_WRAP_OBJ) $(KERNEL_COMM_WRAP_C)

FORCE:

depend:
	makedepend -- $(CFLAGS) -- $(SRCS) 
# DO NOT DELETE THIS LINE -- mkdep uses it.	


defcom_net.o: liblnp.h /usr/include/arpa/inet.h /usr/include/asm/errno.h
defcom_net.o: /usr/include/asm/sigcontext.h /usr/include/asm/socket.h
defcom_net.o: /usr/include/asm/sockios.h /usr/include/bits/byteswap.h
defcom_net.o: /usr/include/bits/confname.h /usr/include/bits/endian.h
defcom_net.o: /usr/include/bits/environments.h /usr/include/bits/errno.h
defcom_net.o: /usr/include/bits/fcntl.h /usr/include/bits/in.h
defcom_net.o: /usr/include/bits/local_lim.h /usr/include/bits/netdb.h
defcom_net.o: /usr/include/bits/posix1_lim.h /usr/include/bits/posix2_lim.h
defcom_net.o: /usr/include/bits/posix_opt.h /usr/include/bits/pthreadtypes.h
defcom_net.o: /usr/include/bits/sched.h /usr/include/bits/select.h
defcom_net.o: /usr/include/bits/sigaction.h /usr/include/bits/sigcontext.h
defcom_net.o: /usr/include/bits/siginfo.h /usr/include/bits/signum.h
defcom_net.o: /usr/include/bits/sigset.h /usr/include/bits/sigstack.h
defcom_net.o: /usr/include/bits/sigthread.h /usr/include/bits/sockaddr.h
defcom_net.o: /usr/include/bits/socket.h /usr/include/bits/stat.h
defcom_net.o: /usr/include/bits/stdio_lim.h /usr/include/bits/time.h
defcom_net.o: /usr/include/bits/types.h /usr/include/bits/uio.h
defcom_net.o: /usr/include/bits/wchar.h /usr/include/bits/wordsize.h
defcom_net.o: /usr/include/bits/xopen_lim.h /usr/include/endian.h
defcom_net.o: /usr/include/errno.h /usr/include/fcntl.h
defcom_net.o: /usr/include/features.h /usr/include/_G_config.h
defcom_net.o: /usr/include/gconv.h /usr/include/getopt.h
defcom_net.o: /usr/include/gnu/stubs.h /usr/include/libio.h
defcom_net.o: /usr/include/limits.h /usr/include/linux/errno.h
defcom_net.o: /usr/include/linux/limits.h /usr/include/netdb.h
defcom_net.o: /usr/include/netinet/in.h /usr/include/rpc/netdb.h
defcom_net.o: /usr/include/signal.h /usr/include/stdint.h
defcom_net.o: /usr/include/sys/cdefs.h /usr/include/sys/select.h
defcom_net.o: /usr/include/sys/socket.h /usr/include/sys/stat.h
defcom_net.o: /usr/include/sys/sysmacros.h /usr/include/sys/time.h
defcom_net.o: /usr/include/sys/types.h /usr/include/sys/ucontext.h
defcom_net.o: /usr/include/sys/uio.h /usr/include/time.h
defcom_net.o: /usr/include/ucontext.h /usr/include/unistd.h
defcom_net.o: /usr/include/wchar.h
defcom_net.o: /usr/local/lib/gcc-lib/i686-pc-linux-gnu/3.0.1/include/limits.h
defcom_net.o: /usr/local/lib/gcc-lib/i686-pc-linux-gnu/3.0.1/include/stdarg.h
defcom_net.o: /usr/local/lib/gcc-lib/i686-pc-linux-gnu/3.0.1/include/stddef.h
defcom_net.o: /usr/local/lib/gcc-lib/i686-pc-linux-gnu/3.0.1/include/stdio.h
defcom_net.o: /usr/local/lib/gcc-lib/i686-pc-linux-gnu/3.0.1/include/syslimits.h
exchange_stamps.o: ../include/constants.h ../include/stampdev.h liblnp.h
exchange_stamps.o: /usr/include/alloca.h /usr/include/arpa/inet.h
exchange_stamps.o: /usr/include/asm/ioctl.h /usr/include/asm/ioctls.h
exchange_stamps.o: /usr/include/asm/posix_types.h
exchange_stamps.o: /usr/include/asm/sigcontext.h /usr/include/asm/socket.h
exchange_stamps.o: /usr/include/asm/sockios.h /usr/include/asm/types.h
exchange_stamps.o: /usr/include/bits/byteswap.h /usr/include/bits/confname.h
exchange_stamps.o: /usr/include/bits/endian.h /usr/include/bits/environments.h
exchange_stamps.o: /usr/include/bits/fcntl.h /usr/include/bits/in.h
exchange_stamps.o: /usr/include/bits/initspin.h /usr/include/bits/ioctls.h
exchange_stamps.o: /usr/include/bits/ioctl-types.h
exchange_stamps.o: /usr/include/bits/local_lim.h /usr/include/bits/netdb.h
exchange_stamps.o: /usr/include/bits/posix1_lim.h
exchange_stamps.o: /usr/include/bits/posix2_lim.h
exchange_stamps.o: /usr/include/bits/posix_opt.h
exchange_stamps.o: /usr/include/bits/pthreadtypes.h /usr/include/bits/sched.h
exchange_stamps.o: /usr/include/bits/select.h /usr/include/bits/sigaction.h
exchange_stamps.o: /usr/include/bits/sigcontext.h /usr/include/bits/siginfo.h
exchange_stamps.o: /usr/include/bits/signum.h /usr/include/bits/sigset.h
exchange_stamps.o: /usr/include/bits/sigstack.h /usr/include/bits/sigthread.h
exchange_stamps.o: /usr/include/bits/sockaddr.h /usr/include/bits/socket.h
exchange_stamps.o: /usr/include/bits/stat.h /usr/include/bits/stdio_lim.h
exchange_stamps.o: /usr/include/bits/time.h /usr/include/bits/types.h
exchange_stamps.o: /usr/include/bits/uio.h /usr/include/bits/waitflags.h
exchange_stamps.o: /usr/include/bits/waitstatus.h /usr/include/bits/wchar.h
exchange_stamps.o: /usr/include/bits/wordsize.h /usr/include/bits/xopen_lim.h
exchange_stamps.o: /usr/include/endian.h /usr/include/fcntl.h
exchange_stamps.o: /usr/include/features.h /usr/include/_G_config.h
exchange_stamps.o: /usr/include/gconv.h /usr/include/getopt.h
exchange_stamps.o: /usr/include/gnu/stubs.h /usr/include/libio.h
exchange_stamps.o: /usr/include/limits.h /usr/include/linux/limits.h
exchange_stamps.o: /usr/include/linux/posix_types.h
exchange_stamps.o: /usr/include/linux/stddef.h /usr/include/linux/types.h
exchange_stamps.o: /usr/include/netdb.h /usr/include/netinet/in.h
exchange_stamps.o: /usr/include/pthread.h /usr/include/rpc/netdb.h
exchange_stamps.o: /usr/include/sched.h /usr/include/signal.h
exchange_stamps.o: /usr/include/stdint.h /usr/include/stdlib.h
exchange_stamps.o: /usr/include/string.h /usr/include/sys/cdefs.h
exchange_stamps.o: /usr/include/sys/ioctl.h /usr/include/sys/select.h
exchange_stamps.o: /usr/include/sys/socket.h /usr/include/sys/stat.h
exchange_stamps.o: /usr/include/sys/sysmacros.h /usr/include/sys/time.h
exchange_stamps.o: /usr/include/sys/ttydefaults.h /usr/include/sys/types.h
exchange_stamps.o: /usr/include/sys/ucontext.h /usr/include/sys/uio.h
exchange_stamps.o: /usr/include/time.h /usr/include/ucontext.h
exchange_stamps.o: /usr/include/unistd.h /usr/include/wchar.h
exchange_stamps.o: /usr/include/xlocale.h
exchange_stamps.o: /usr/local/lib/gcc-lib/i686-pc-linux-gnu/3.0.1/include/limits.h
exchange_stamps.o: /usr/local/lib/gcc-lib/i686-pc-linux-gnu/3.0.1/include/stdarg.h
exchange_stamps.o: /usr/local/lib/gcc-lib/i686-pc-linux-gnu/3.0.1/include/stddef.h
exchange_stamps.o: /usr/local/lib/gcc-lib/i686-pc-linux-gnu/3.0.1/include/stdio.h
exchange_stamps.o: /usr/local/lib/gcc-lib/i686-pc-linux-gnu/3.0.1/include/syslimits.h
