qD-WARD package consists of an application and a kernel module. 
Application performs attack detection and calculates rate limits.
Module enforces rate limits on outgoing traffic. 

COMPILING 

Customize indicated fields in Makefile and kernel/Makefile. 
Change configuration files to contain proper source network 
prefix (prefix.config) and customize D-WARD options (dward.config). 
       make depend
       make
       make install
This will compile and install both the application and the kernel module.

Make a dward device by doing
     mknod /dev/dward c 146 0

INSTALLING THE KERNEL MODULE

You should be able to do "insmod rl" without error messages. If you get 
error message indicating that no module was found, this means that MODDIR in
Makefile is not one of system directories traversed by insmod. However,
insmod will take the complete path to rl.o and install it. 
If kernel crashes after installing the module or during running, 
decrease kernel hash table sizes indicated in dward.config and recompile. 

RUNNING DWARD

All instructions are contained in man page. If -s option is given, D-WARD 
expects to find "stats" directory in the current working directory. If -d or 
-dd options are given, D-WARD expects to find "debug" directory in the
current working directory. To delete statistics and debug files do
	make call


