#ifndef __STAMPDEV_H
#define __STAMPDEV_H

#define	DIO_SETPEERMARK	0
#define	DIO_SETMYMARK	1

struct stampdev {
	unsigned int peer;
	int mark;
};

/* Major device number */
#define STAMPDEV_MAJOR 148

#endif
