/*
*  This is a SWIG interface file. In the header the includes are added.
*  At the bottom the %include includes kernel_comm.h, which has the
*  important kernel_comm.c variables and functions that are converted
*  to java.
*/

%module kernel_comm
%header %{
	#include <arpa/inet.h>
	#include <time.h>
	#include <stdlib.h>
	#include <stdio.h>
	#include <string.h>
	#include <signal.h>
	#include <pthread.h>
	#include <unistd.h>
	#include <sys/time.h>
	#include <sys/types.h>
	#include <sys/socket.h>
	#include <sys/stat.h>
	#include <sys/ioctl.h>
	#include <netinet/in.h>
	#include <netdb.h>
	#include <fcntl.h>
	#include <linux/types.h>
	
	
	#include "constants.h"
	#include "stampdev.h"

	#include "kernel_comm.h"
%}

/*
* The %javaconst(1) initializes all wrapped constants 
* The %include with stampdev.h makes the C kernel structure in a 
* java Object
* The %include with kernel_comm.h makes the kernel_functions from 
* kernel_comm.c into java usable functions
* 
*/
%include "arrays_java.i"
%javaconst(1);

/*
* JAVA_ARRAYSOFCLASSES is a predefined function that allows
* the struct stampdev to be generated as an array of that class
*/
JAVA_ARRAYSOFCLASSES(struct stampdev);

%include "stampdev.h"
%include "kernel_comm.h"
