#ifndef __STAMPDEV_H
#define __STAMPDEV_H

#define	DIO_SETPEERMARK	     0
#define	DIO_SETMYMARK	     1
#define DIO_CHILD_DISCOVERED 2

struct stampdev {
	unsigned int peer;
	int legit;
        int monitor;
};

/* Major device number */
#define STAMPDEV_MAJOR 148

#endif
