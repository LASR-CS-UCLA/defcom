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

%include "kernel_comm.h"
