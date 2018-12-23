#include <stdio.h> /*perror*/
#include <stdlib.h> /*abort rand*/
#include <unistd.h> /*close*/
#include <time.h> /*time*/
#include <string.h> /*memset*/
#include <sys/types.h> /*socket*/
#include <sys/socket.h> /*socket*/
#include <netinet/in.h> /*sockadd_in*/
#include <netinet/ip.h> /*sockadd_in*/
#include <arpa/inet.h> /*inet_addr*/

#define CONECT_PROBABILITY 		30
#define DISCONECT_PROBABILITY 	10
#define SEND_PROBABILITY 		40
#define NUM_OF_CLIENTS 			2

void SockInit(int* _sock)
{
	int i;
	
	for(i = 0 ; i < NUM_OF_CLIENTS ; ++i)
	{
		_sock[i] = -1;
	}	
}

int Probability(int _prob)
{
	int rnd;

  	srand (time(NULL));

  	rnd = rand() % 100;
	
	return rnd < _prob;
}

int main(int argc, char* argv[])
{
	int sock[NUM_OF_CLIENTS], i, round = 0, len;
	size_t sent_bytes;
	char data[1024];
	struct sockaddr_in sockIn = {0};
	
	sockIn.sin_family = AF_INET;	
	sockIn.sin_addr.s_addr = inet_addr(argv[1]);
	sockIn.sin_port = htons(atoi(argv[2]));

	SockInit(sock);
	
	
	while(round < atoi(argv[3]))
	{
		for(i = 0 ; i < NUM_OF_CLIENTS ; ++i)
		{
			if(sock[i] < 0)
			{
				if(Probability(CONECT_PROBABILITY))
				{
					sock[i] = socket(AF_INET, SOCK_STREAM, 0);
					
					if(sock[i] < 0)
					{
						sprintf(data, "socket faild, round %d, sock %d.\n", round, i);

						perror(data);
					}
					else
					{
						if(connect(sock[i], (struct sockaddr*)&sockIn, sizeof(sockIn)) == -1)
						{
							sock[i] = -1;
							
							sprintf(data, "connect faild, round %d, sock %d.\n", round, i);

							perror(data);
						}
					}
					
				}
			}
			else
			{
				if(Probability(DISCONECT_PROBABILITY))
				{
					shutdown(sock[i], SHUT_RDWR);

					close(sock[i]);
					
					sock[i] = -1;
				}
				else if(Probability(SEND_PROBABILITY))
				{
					memset(data, 0, sizeof(data));
					
					len = sprintf(data, "send message, round %d, sock %d.\n", round, i);
					
					sent_bytes = send(sock[i], data, len, 0);

					if(sent_bytes < 0)
					{
						sprintf(data, "send faild, round %d, sock %d.\n", round, i);

						perror(data);
					}
					
					memset(data, 0, sizeof(data));

					sent_bytes = recv(sock[i], data, sizeof(data) - 1, 0);

					if(sent_bytes < 0 || len != sizeof(sockIn))
					{
						sprintf(data, "recv faild, round %d, sock %d.\n", round, i);

						perror(data);
					}
					
					printf("%s\n", data);
				}
			}
		}
		
		++round;
	}

	return 0;
}
