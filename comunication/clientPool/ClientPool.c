#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 500
#endif /*_POSIX_C_SOURCE*/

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
#define NUM_OF_CLIENTS 			1000
#define DATA_SIZE 				1024

typedef struct
{
    char* 	m_ip;
    int 	m_port;
}Info;

/*******************
InitArg
*******************/
static int InitArg(const int _argc, char* const* _argv, Info* _info)
{
    int opt = 0;
    
    _info->m_ip = "127.0.0.1";
    _info->m_port = 8080;

    while((opt = getopt(_argc, _argv, "i:p:")) != -1)
    {
        switch(opt)
        {
            case 'i':
                _info->m_ip = optarg;
                break;
                
            case 'p':
                _info->m_port = atoi(optarg);
                break;

            default:
 
                printf("Usage: %s, -i IP, -p Port\n", _argv[0]);
                return 0;
        }
    }
    
    printf("ip %s, port %d\n", _info->m_ip, _info->m_port);

    return 1;
}


/*******************
SockInit
*******************/
void SockInit(int* _sock, struct sockaddr_in* _sockIn, Info _info)
{
	int i;
	
	_sockIn->sin_family = AF_INET;	
	_sockIn->sin_addr.s_addr = inet_addr(_info.m_ip);
	_sockIn->sin_port = htons(_info.m_port);

	for(i = 0 ; i < NUM_OF_CLIENTS ; ++i)
	{
		_sock[i] = -1;
	}	
}

/*******************
Probability
*******************/
int Probability(int _prob)
{
	int rnd;

  	rnd = rand() % 100;
	
	return rnd < _prob;
}

/*******************
NotConectedSocket
*******************/
int NotConectedSocket(int* _sock, struct sockaddr_in _sockIn, int _index, int _round)
{
	char data[DATA_SIZE] = {0};

	if(Probability(CONECT_PROBABILITY))
	{
		_sock[_index] = socket(AF_INET, SOCK_STREAM, 0);
		
		if(_sock[_index] < 0)
		{
			sprintf(data, "socket faild, round %d, sock %d.\n", _round, _index);

			perror(data);
			
			return 0;
		}
		else
		{
			if(connect(_sock[_index], (struct sockaddr*)&_sockIn, sizeof(_sockIn)) == -1)
			{
				_sock[_index] = -1;
				
				sprintf(data, "connect faild, round %d, sock %d.\n", _round, _index);

				perror(data);
				
				return 0;
			}
		}
	}
	
	return 1;
} 

/*******************
ConectedSocket
*******************/
int ConectedSocket(int* _sock, int _index, int _round)
{
	int len, sent_bytes = 0, recv_bytes = 0;
	char data[DATA_SIZE] = {0};

	if(Probability(DISCONECT_PROBABILITY))
	{
		close(_sock[_index]);
		
		_sock[_index] = -1;
	}
	else if(Probability(SEND_PROBABILITY))
	{
		len = sprintf(data, "send message, round %d, sock %d.\n", _round, _index);
		
		sent_bytes = send(_sock[_index], data, len, 0);

		if(sent_bytes < 0)
		{
			sprintf(data, "send faild, round %d, sock %d.\n", _round, _index);

			perror(data);
			
			return 0;
		}
		
		recv_bytes = recv(_sock[_index], data, DATA_SIZE - 1, 0);

		if(recv_bytes < 0)
		{
			sprintf(data, "recv faild, round %d, sock %d.\n", _round, _index);

			perror(data);
			
			return 0;
		}
		
		data[recv_bytes] = 0;
		
		printf("%s\n", data);
	}
	
	return 1;
} 

/*******************
main
*******************/
int main(int argc, char* argv[])
{
	Info info = {0};
	int sock[NUM_OF_CLIENTS] = {0}, i = 0, round = 0, retval = 1;
	struct sockaddr_in sockIn = {0};
	
	srand (time(NULL));

	InitArg(argc, argv, &info);
	
	SockInit(sock, &sockIn, info);
	
	while(retval)
	{
		for(i = 0 ; i < NUM_OF_CLIENTS ; ++i)
		{
			if(sock[i] < 0)
			{
				retval = NotConectedSocket(sock, sockIn, i, round);
				
				if(!retval)
				{
					break;
				}
			}
			else
			{
				retval = ConectedSocket(sock, i, round);
				
				if(!retval)
				{
					break;
				}
			}
		}
		
		++round;
	}

	return 0;
}
