#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

char* ntoa(__u32 address)
{
	char result[17];
	struct in_addr in;
	in.s_addr = address;
 	strcpy(result,inet_ntoa(in));
}

