#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <stdio.h> /*printf*/
#include <string.h> /*strcmp*/
#include <stdlib.h> /*atoi*/
#include <errno.h>
#include <unistd.h>/*pause*/
#include <sys/types.h>/*mkfifo*/
#include <sys/stat.h>/*mkfifo*/
#include <fcntl.h>/*open*/

#define DEFAULT_FILE_NAME "pingPongFifo"

typedef struct
{
    int v;
    int s;
    int r;
    char* fileName;
} Pong;

static int pongInit(int _argc, char* _argv[], Pong* _pong)
{
    int opt = 0;
    
    _pong->v = 0;
    _pong->s = 250;
    _pong->r = 64;
    _pong->fileName = DEFAULT_FILE_NAME;

    while((opt = getopt(_argc, _argv, "vf:s:r:")) != -1)
    {
        switch(opt)
        {
            case 'v':
                _pong->v = 1;
                break;
            case 'f':
                _pong->fileName = optarg;
                break;
            case 's':
                _pong->s = atoi(optarg) * 1000;
                break;
            case 'r':
                _pong->r = atoi(optarg);
                break;
            default:
                printf("Usage: %s, -v -f[name of file] -s[work simulation [mSec]], -r[read buff size]\n", _argv[0]);
                break;
        }
    }
    printf("v is %d, file name is %s, the work simulation is %d mSec, the buff size is %d\n", _pong->v, _pong->fileName, _pong->s / 1000, _pong->r);

    return 1;
}

int main(int argc, char* argv[])
{
    int len = 0, fd = 0, messageCounter = 0;
    char *messagePong;
    Pong pong;

    if(!pongInit(argc, argv, &pong))
    {
        perror("init");
        return 1;
    }

    messagePong = (char*)malloc(pong.r);

    if(NULL == messagePong)
    {
        perror("malloc");
        return errno;
    }
    
    if(pong.v)
    {
        printf("messagePong malloc\n");
    }

    if(pong.v)
    {
        printf("pong    opening file\n");
    }

    fd = open(pong.fileName, O_RDONLY);
    
    if(pong.v)
    {
        printf("pong    file open\n");
    }

    while((len = read(fd, messagePong, pong.r)) != 0)
    {
        usleep(pong.s);
        
        if(pong.v)
        {
            printf("pong    write\n");
        }
        
        write(0, messagePong, len);
        ++messageCounter;
    }


    close(fd);

    if(pong.v)
    {
        printf("pong    file close\n");
    }

    free(messagePong);

    if(pong.v)
    {
        printf("messagePong free\n");
    }

    if(pong.v)
    {
        printf("pong    over read message %d times\n", messageCounter);
    }


    return 0;
}

