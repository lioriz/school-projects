#include <stdio.h>
#include <netdb.h>

extern int h_errno;

int main(int argc, char* argv[])
{
	struct hostent* host;
	int i;
	
	host = gethostbyname(argv[1]);
	
	if(host == NULL)
	{
		return -1;
	}
	
	printf("Name- %s\n", host->h_name);
	
	
	printf("addres- %s\n", host->h_addr_list[0]);
	
	return 0;
}
