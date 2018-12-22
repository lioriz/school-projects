#include <stdio.h> /*perror*/
#include <stdlib.h> /*abort*/
#include <unistd.h> /*close*/
#include <string.h> /*memset*/
#include <sys/types.h> /*socket*/
#include <sys/socket.h> /*socket*/
#include <netinet/in.h> /*sockadd_in*/
#include <netinet/ip.h> /*sockadd_in*/
#include <arpa/inet.h> /*inet_addr*/


int main(int argc, char* argv[])
{
	int sock;
	int len;
	size_t sent_bytes;
	char data[1024];
	struct sockaddr_in sockIn = {0};
	
	sock = socket(AF_INET, SOCK_STREAM, 0);
	
	if(sock < 0)
	{
		perror("socket faild");
		abort();
	}
	
	sockIn.sin_family = AF_INET;	
	sockIn.sin_addr.s_addr = inet_addr(argv[1]);
	sockIn.sin_port = htons(atoi(argv[2]));
	
	if(connect(sock, (struct sockaddr*)&sockIn, sizeof(sockIn)) == -1)
	{
		perror("connect faild");
		abort();
	}

	while(1)
	{
	
		printf("Please enter srting to send (Q to quit)\n");
		
		if(fgets(data, 1024, stdin) == NULL)
		{
			perror("fgets faild");
			abort();
		}
		
		sent_bytes = send(sock, data, strlen(data), 0);

		if(sent_bytes < 0)
		{
			perror("sendto faild");
			abort();
		}

		if(!strcmp(data, "Q\n"))
		{
			sent_bytes = recv(sock, data, sizeof(data) - 1, 0);

			if(sent_bytes < 0)
			{
				perror("recv faild");
				abort();
			}
			
			printf("%s\n", data);
			
			if(fgets(data, 1024, stdin) == NULL)
			{
				perror("fgets faild");
				abort();
			}
			
			sent_bytes = send(sock, data, strlen(data), 0);
			
			if(sent_bytes < 0)
			{
				perror("sendto faild");
				abort();
			}

			printf("Good by\n");
			return 0;
			
		}
		
		memset(data, 0, sizeof(data));
		len = sizeof(sockIn);

		sent_bytes = recv(sock, data, sizeof(data) - 1, 0);

		if(sent_bytes < 0 || len != sizeof(sockIn))
		{
			perror("recvfrom faild");
			abort();
		}
		
		printf("%s\n", data);
	}
	
	return 0;
}
