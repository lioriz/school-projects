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
#define MAXFILENAME 256
typedef struct
{
    int v;
    int s;
    int c;
    int d;
    int n;
    char* fileName;
} Ping;

int PingInit(int _argc, char* _argv[], Ping* _ping)
{
    int opt = 0;
    
    _ping->v = 0;
    _ping->s = 250;
    _ping->c = 0;
    _ping->d = 0;
    _ping->n = 10;
    _ping->fileName = DEFAULT_FILE_NAME;

    while((opt = getopt(_argc, _argv, "vf:s:cdn:")) != -1)
    {
        switch(opt)
        {
            case 'v':
                _ping->v = 1;
                break;
            case 'f':
                _ping->fileName = optarg;
                break;
            case 's':
                _ping->s = atoi(optarg) * 1000;
                break;
            case 'c':
                _ping->c = 1;
                break;
            case 'd':
                _ping->d = 1;
                break;
            case 'n':
                _ping->n = atoi(optarg);
                break;
            default:
                printf("Usage: %s, -v -f[name of file] -s[work simulation [mSec]], -c[create file], -d[delete] -n[# of writes]\n", _argv[0]);
                break;
        }
    }

    printf("v is %d, file name is %s, the work simulation is %d mSec, create %d, delete %d, number of writes %d\n", _ping->v, _ping->fileName, _ping->s / 1000, _ping->c, _ping->d, _ping->n);

    return 1;

}

int main(int argc, char* argv[])
{
    int i = 0, len = 0, fd = 0, messageCounter = 0;
    char messagePing[MAXFILENAME];
    Ping ping;

    if(!PingInit(argc, argv, &ping))
    {
        perror("init");
        return 1;
    }

    if(ping.c)
    {
        if(mkfifo(ping.fileName, 0666))
        {
            perror("mkfifo");
            return errno;
        }
        
        if(ping.v)
        {
            printf("ping    mkfifo\n");
        }
    }

    if(ping.v)
    {
        printf("ping    opening file\n");
    }

    fd = open(ping.fileName, O_WRONLY);
    
    if(ping.v)
    {
        printf("ping    file open\n");
    }

    for(i = 0 ; i < ping.n ; ++i)
    {
        len = sprintf(messagePing, "Message number %d\n", i + 1);
        usleep(ping.s);
        write(fd, messagePing, len - 1);
        
        if(ping.v)
        {
            printf("ping write\n");
        }
        
        write(0, messagePing, len);
        ++messageCounter;
    }


    close(fd);

    if(ping.v)
    {
        printf("ping    file close\n");
    }

    if(ping.d)
    {
        unlink(ping.fileName);
        if(ping.v)
        {
            printf("ping    unlink\n");
        }
    }

    if(ping.v)
    {
        printf("ping over write message %d times\n", messageCounter);
    }

    return 0;
}

