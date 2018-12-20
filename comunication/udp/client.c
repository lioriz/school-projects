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
	int sock, len;
	size_t sent_bytes;
	char data[1024];
	struct sockaddr_in sockIn;
	
	len = sizeof(sockIn);
	
	sock = socket(AF_INET, SOCK_DGRAM, 0);
	
	if(sock < 0)
	{
		perror("socket faild");
		abort();
	}
	
	memset(&sockIn, 0, sizeof(sockIn));
	
	sockIn.sin_family = AF_INET;	
	sockIn.sin_addr.s_addr = inet_addr(argv[1]);
	sockIn.sin_port = htons(atoi(argv[2]));
	while(1)
	{
	
		printf("Please enter srting to send (Q to quit)\n");
		
		if(fgets(data, 1024, stdin) == NULL)
		{
			perror("fgets faild");
			abort();
		}
		
		if(!strcmp(data, "Q\n"))
		{
			printf("Good by\n");
			close(sockIn);
			return 0;
			
		}
		
		sent_bytes = sendto(sock, data, strlen(data), 0, (struct sockaddr*)&sockIn, sizeof(sockIn));

		if(sent_bytes < 0)
		{
			perror("sendto faild");
			abort();
		}

		memset(data, 0, sizeof(data));
		len = sizeof(sockIn);

		sent_bytes = recvfrom(sock, data, sizeof(data) - 1, 0, (struct sockaddr*)&sockIn, (socklen_t*)&len);

		if(sent_bytes < 0 || len != sizeof(sockIn))
		{
			perror("sendto faild");
			abort();
		}
		
		printf("%s\n", data);
	}
	
	return 0;
}
