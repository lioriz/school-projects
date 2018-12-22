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
	int sock = 0, len = 0, retval = 0;
	size_t sent_bytes = 0;
	char data[1024];
	struct sockaddr_in sockIn;
	
	len = sizeof(sockIn);
	sock = socket(AF_INET, SOCK_STREAM, 0);
	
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
		close(sock);
		abort();
	}

	retval = listen(sock, 0);
	
	if(retval == -1)
	{
		perror("listen faild");
		close(sock);
		abort();
	}
	
	retval = accept(sock, (struct sockaddr*) &sockIn, (socklen_t*) &len);
	
	if(retval == -1)
	{
		perror("accept faild");
		close(sock);
		abort();
	}

	while(1)
	{
		memset(data, 0, sizeof(data));
		len = sizeof(sockIn);
	
		sent_bytes = recv(retval, data, sizeof(data) - 1, 0);

		if(sent_bytes < 0)
		{
			perror("recv faild");
			abort();
		}
		
		printf("Receive: %s\n", data);
			
		if(!strcmp(data, "Q\n"))
		{
			strcpy(data, "Please enter password\n"); 

			sent_bytes = send(retval, data, strlen(data), 0);
			
			memset(data, 0, sizeof(data));
		
			sent_bytes = recv(retval, data, sizeof(data) - 1, 0);

			if(sent_bytes < 0)
			{
				perror("recv faild");
				abort();
			}
			
			if(!strcmp(data, "1234\n"))
			{
				printf("Good by\n");
				return 0;
			}
						
			printf("Wrong password\n");
		}
		else
		{
			strcpy(data, "Thanks\n"); 

			sent_bytes = send(retval, data, strlen(data), 0);

			if(sent_bytes < 0)
			{
				perror("sendto faild");
				abort();
			}
		}		
	}
	
	return 0;
}
