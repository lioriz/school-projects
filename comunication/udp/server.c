#include <stdio.h> /*perror*/
#include <stdlib.h> /*abort*/
#include <string.h> /*memset*/
#include <sys/types.h> /*socket*/
#include <sys/socket.h> /*socket*/
#include <netinet/in.h> /*sockadd_in*/
#include <netinet/ip.h> /*sockadd_in*/
#include <arpa/inet.h> /*inet_addr*/


int main(int argc, char* argv[])
{
	int sock = 0, len = 0;
	size_t sent_bytes = 0;
	char data[1024];
	struct sockaddr_in sockIn;
	
	sock = socket(AF_INET, SOCK_DGRAM, 0);
	
	if(sock < 0)
	{
		perror("socket faild");
		abort();
	}
	
	
	memset(&sockIn, 0, sizeof(sockIn));
	memset(data, 0, sizeof(data));
	
	sockIn.sin_family = AF_INET;	
	sockIn.sin_addr.s_addr = INADDR_ANY;
	sockIn.sin_port = htons(atoi(argv[1]));
	
	if(bind(sock, (const struct sockaddr*) &sockIn, sizeof(sockIn)) < 0)
	{
		perror("bind faild");
		abort();
	}

	while(1)
	{
		memset(data, 0, sizeof(data));
		len = sizeof(sockIn);
	
		sent_bytes = recvfrom(sock, data, sizeof(data) - 1, 0, (struct sockaddr*)&sockIn, (socklen_t*)&len);

		if(sent_bytes < 0 || len != sizeof(sockIn))
		{
			perror("sendto faild");
			abort();
		}
		
		printf("Receive: %s\n", data);
		
		strcpy(data, "Thanks\n"); 

		sent_bytes = sendto(sock, data, strlen(data), 0, (struct sockaddr*)&sockIn, sizeof(sockIn));

		if(sent_bytes < 0)
		{
			perror("sendto faild");
			abort();
		}
	}
		
	return 0;
}
