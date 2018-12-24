#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 500
#endif /*_POSIX_C_SOURCE*/

#include <stdio.h> /*perror*/
#include <stdlib.h> /*abort*/
#include <unistd.h> /*close*/
#include <string.h> /*memset*/
#include <sys/types.h> /*socket*/
#include <sys/time.h> /*fd_set*/
#include <sys/socket.h> /*socket*/
#include <netinet/in.h> /*sockadd_in*/
#include <netinet/ip.h> /*sockadd_in*/
#include <arpa/inet.h> /*inet_addr*/
#include <fcntl.h> /*fcntl*/
#include <errno.h> /*errno*/
#include <signal.h> /*signal handler*/
#include <stdint.h> /*signal handler*/

#include "list_itr.h"

#define MAX_SIZE	1000
#define QUEUE_SIZE 	512
#define MAX_ACCEPT 	256
#define DATA_SIZE 	1024

int run;

typedef struct 
{
	int 				m_sock;
	List* 				m_clientList;
	struct sockaddr_in 	m_sockIn;
	fd_set				m_temp;
	fd_set				m_master;
}Server;

enum
{
		
		SigPipe = 0,
		SigInt,
		SigNum
		
}SigHandle;

typedef struct
{
    int 	m_port;
}Info;

/*************
sigpipe_handler
**************/
void sigpipe_handler(int sig)
{}

/*************
sigint_handler
**************/
void sigint_handler(int sig)
{
    write(0, "  SIGINIT\n", 10); 
    
    run = 0;
}

/*******************
InitArg
*******************/
int InitArg(const int _argc, char* const* _argv, Info* _info)
{
    int opt = 0;
    
    _info->m_port = 8080;

    while((opt = getopt(_argc, _argv, "p:")) != -1)
    {
        switch(opt)
        {
            case 'p':
                _info->m_port = atoi(optarg);
                break;

            default:
 
                printf("Usage: %s -p Port\n", _argv[0]);
                return -1;
        }
    }
    
    printf("port %d\n", _info->m_port);

    return 0;
}

 
/*************
SignalInit
**************/
int SignalInit(struct sigaction *_sigHandle)
{
    int retval;
    
    _sigHandle[SigPipe].sa_handler = sigpipe_handler;
    _sigHandle[SigPipe].sa_flags = 0;
    sigemptyset(&_sigHandle[SigPipe].sa_mask);	

	_sigHandle[SigInt].sa_handler = sigint_handler;
    _sigHandle[SigInt].sa_flags = 0;
    sigemptyset(&_sigHandle[SigInt].sa_mask);

	retval = sigaction(SIGPIPE, &_sigHandle[SigPipe], NULL); 
	
	if(retval < 0)
	{
		perror("SIGPIPE, sock disconect");
		return -1;
	}

    retval = sigaction(SIGINT, &_sigHandle[SigInt], NULL); 
	
	if(retval < 0)
	{
		perror("SIGINT, sock disconect");
		return -1;
	}
	
	return 0;
}

/*************
SinInit
**************/
void SinInit(struct sockaddr_in* _sin, int _port)
{
	_sin->sin_family = AF_INET;	
	_sin->sin_addr.s_addr = INADDR_ANY;
	_sin->sin_port = htons(_port);
}

/*************
FdSetInit
**************/
void FdSetInit(Server* _server)
{
	FD_ZERO(&(_server->m_master));
	
	FD_SET(_server->m_sock, &(_server->m_master));
}

/*************
NoBlock
**************/
int NoBlock(int _sock)
{							   
	int flags = 0;
	
	flags = fcntl(_sock, F_GETFL);
	
	if(flags < 0)
	{
		perror("fcntl F_GETFL faild");
		return -1;
	}
	
	flags = fcntl(_sock, F_SETFL, flags | O_NONBLOCK);
	
	if(flags < 0)
	{
		perror("fcntl F_SETFL faild");
		return -1;
	}
	
	return 0;
}

/*************
SocketInit
**************/
int SocketInit(Server* _server)
{
    int retval = 0, len = 1;

	_server->m_sock = socket(AF_INET, SOCK_STREAM, 0);
	
	close(_server->m_sock);

	if(_server->m_sock == -1)
	{
		perror("socket faild");
		return -1;
	}
	
	FdSetInit(_server);
	
	retval = setsockopt(_server->m_sock, SOL_SOCKET, SO_REUSEADDR, &len, sizeof(len));
	
	if(retval == -1)
	{
		perror("setsockopt faild");
		return -1;
	}
	
	retval = NoBlock(_server->m_sock);

	if(retval == -1)
	{
		perror("NoBlock faild");
		return -1;
	}

	retval = bind(_server->m_sock, (const struct sockaddr*) &(_server->m_sockIn), sizeof(_server->m_sockIn));
	
	if(retval == -1)
	{
		perror("bind faild");
		return -1;
	}

	retval = listen(_server->m_sock, 400);
	
	if(retval == -1)
	{
		perror("listen faild");
		return -1;
	}
	
	return 0;
}


/*************
InitFunc
**************/
void InitFunc(struct sigaction* _sigHandle, Server* _server, const int _argc, char* const* _argv)
{
	Info info;
	int retval = 0;

	InitArg(_argc, _argv, &info);
	
	retval = SignalInit(_sigHandle);

	if(retval == -1)
	{
		perror("SignalInit faild");
		run = 0;
		return;
	}
	
	SinInit(&(_server->m_sockIn), info.m_port);
	
	_server->m_clientList = List_Create();
	
	if(_server->m_clientList == NULL)
	{
		perror("List_Create faild");
		run = 0;
		return;
	}

	retval = SocketInit(_server);
	
	if(retval == -1)
	{
		perror("SocketInit faild");
		run = 0;
		return;
	}
	
	run = 1;
}

/*************
SelectFunf
**************/
int SelectFunf(Server* _server)
{
	int retval = 0;
	_server->m_temp = _server->m_master;
	
	retval = select(MAX_SIZE + 1, &(_server->m_temp), NULL, NULL, NULL);
	
	if(retval < 0 && errno != EINTR)
	{
		perror("select");
	}
	
	return retval;
}


/*************
ConectToNew
**************/
int ConectToNew(Server* _server)
{
	int sock = 0, i = 0;
	unsigned int len = 1;
	List_Result listStat;
	
	for(i = 0 ; i < MAX_ACCEPT ; ++i)
	{
		sock = accept(_server->m_sock, (struct sockaddr*) &(_server->m_sockIn), &len);

		if(sock == -1 && errno != EAGAIN && errno != EWOULDBLOCK)
		{
			perror("accept faild");
			return -1;
		}
		
		if(sock == -1)
		{
			break;
		}
		
		if(List_Size(_server->m_clientList) == MAX_SIZE)
		{
			close(sock);
			break;
		}
		
		FD_SET(sock, &(_server->m_master));
		
		listStat = List_PushHead(_server->m_clientList, (void*)(intptr_t)sock);
		
		if(listStat != LIST_SUCCESS)
		{
			perror("List_PushHead faild");
			
			FD_CLR(sock, &(_server->m_master));
			
			close(sock);
		}
	}
	
	return 0;
}		
		
		
/*************
Receivemessage
**************/
void Receivemessage(Server* _server)
{
	int sock, sent_bytes = 0, recv_bytes = 0;
	ListItr it, end, remove;
	char data[DATA_SIZE];
	
	end = ListItr_End(_server->m_clientList);
	it = ListItr_Begin(_server->m_clientList);
	
	while(it != end)
	{
		sock = (intptr_t)ListItr_Get(it);
		
		it = ListItr_Next(it);
		
		if(FD_ISSET(sock, &(_server->m_temp)))
		{
			recv_bytes = recv(sock, data, DATA_SIZE - 1, 0);

			if(recv_bytes < 0 && errno != EAGAIN && errno != EWOULDBLOCK)
			{
				perror("recv faild");
				FD_CLR(sock, &(_server->m_master));
				close(sock);
				
				remove = ListItr_Prev(it);
				
				ListItr_Remove(remove);
			}

			if(recv_bytes > 0)
			{
				data[recv_bytes] = 0;
				
				printf("Receive: %s\n", data);
				
				sent_bytes = send(sock, "Thanks\n\0", strlen("Thanks\n\0"), 0);

				if(sent_bytes == -1)
				{
					perror("sendto faild");
					FD_CLR(sock, &(_server->m_master));
					close(sock);
					
					remove = ListItr_Prev(it);
				
					ListItr_Remove(remove);
				}
			}
			
			if(recv_bytes == 0)
			{
				FD_CLR(sock, &(_server->m_master));
				close(sock);

				remove = ListItr_Prev(it);
				
				ListItr_Remove(remove);
				
			}
		}
		
	}
}

/*************
CloseAll
**************/
void CloseAll(Server _server)
{
	int sock;
	ListItr it, end;
	
	end = ListItr_End(_server.m_clientList);
	it = ListItr_Begin(_server.m_clientList);
	
	while(it != end)
	{
		sock = (intptr_t)ListItr_Get(it);

		close(sock);
		
		it = ListItr_Next(it);
	}
	
	close(_server.m_sock);
}

/*************
Run
**************/
void Run(Server _server)
{
	while(run)
	{
		SelectFunf(&_server);
		
		ConectToNew(&_server);
		
		Receivemessage(&_server);
	}
}

/*************
Finish
**************/
void Finish(Server _server)
{
	CloseAll(_server);
	
	List_Destroy(&(_server.m_clientList), NULL);
}

/*************
main
**************/
int main(int argc, char* argv[])
{
	Server server = {0};
	struct sigaction sigHandle[SigNum];
	
	InitFunc(sigHandle, &server, argc, argv);

	Run(server);
	
	Finish(server);

	return 0;
}




