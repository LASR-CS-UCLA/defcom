# Application makefile
.SUFFIXES: .c .o

GCC = gcc

INCLUDE = -I../include/ -I.

CFLAGS = -g -c -Wall $(INCLUDE) -D_GNU_SOURCE -fPIC
COMPILE.c=$(GCC) $(CFLAGS) $(INCLUDE)

TARGET = pushback_app
SRCS = pushback.c simple_net.c
OBJS = $(SRCS:.c=.o)

ALL:	$(OBJS)

.c.o:
	$(COMPILE.c) $<

clean: FORCE
	$(RM) *.o 

$(TARGET): $(OBJS)
	gcc -o $(TARGET) $(OBJS) $(LDFLAGS) $(LIBS)

FORCE:

depend:
	makedepend -- $(CFLAGS) -- $(SRCS) 
# DO NOT DELETE THIS LINE -- mkdep uses it.	


