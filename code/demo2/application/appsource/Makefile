
LIBS= 

CINC = -I.
CFLAGS=-O2 -Wall $(CINC) -D_GNU_SOURCE -fPIC
LDFLAGS = 

TARGET = defcom_app
SRCS = defcom_app.c defcom_net.c
OBJS=$(SRCS:.c=.o)

MAKEDEPEND = gcc -M $(CINC)

all: $(TARGET)

clean:
	rm -f *.o *~ *.bak $(TARGET)

realclean: clean
	rm -f .depend*

depend:
	$(MAKEDEPEND) $(SRCS) > .depend


$(TARGET): $(OBJS)
	gcc -o $(TARGET) $(OBJS) $(LDFLAGS) $(LIBS)

%.o: %.c
	gcc -o $*.o -c $*.c $(CFLAGS)
