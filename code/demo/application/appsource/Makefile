
LIBS= -ldefcom_net

CINC = -I. -I./defcom_net
CFLAGS=-O2 -Wall $(CINC)
LDFLAGS = -L./defcom_net

TARGET = defcom_app
SRCS = defcom_app.c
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
