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
	int sock;
	size_t sent_bytes;
	char data[16] = "Hallo world";
	struct sockaddr_in sockIn;
	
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
	
	sent_bytes = sendto(sock, data, strlen(data), 0, (struct sockaddr*)&sockIn, sizeof(sockIn));

	if(sent_bytes < 0)
	{
		perror("sendto faild");
		abort();
	}
	
	return 0;
}
