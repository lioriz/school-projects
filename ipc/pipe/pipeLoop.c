#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#define READ 0
#define WRITE 1

#include <stdio.h> /*printf*/
#include <string.h> /*strcmp*/
#include <stdlib.h> /*atoi*/
#include <errno.h>
#include <unistd.h>/*pause*/
#include <sys/types.h>
#include <sys/wait.h>


int main(int argc, char* argv[])
{
    int v = 0, n = 0, p = 0, c = 0, opt = 0;
    size_t s = 0;
    int fd[2];
    int i, len;
    pid_t childPid = 0;
    useconds_t ConsumerSleep, ProducerSleep;
    char messageWrite[100], messageRead[100];
        
    while((opt = getopt(argc, argv, "vn:p:c:s:")) != -1)
    {
        switch(opt)
        {
            case 'v':
                v = 1;
                break;
            case 'n':
                n = atoi(optarg);
                break;
            case 'p':
                p = atoi(optarg);
                break;
            case 'c':
                c = atoi(optarg);
                break;
            case 's':
                s = atoi(optarg);
                break;
            case '?':
                printf("Usage: %s, -v -n[# of messages] -p[producer work simulation mSec] -c[consumer work simulation mSec] -s[size of read]\n", argv[0]);
                break;
        }

    }

    if(p && c)
    {
        ProducerSleep = p * 1000;
        ConsumerSleep = c * 1000; 
    }
    else
    {
        perror("uninitialize time");
        return 1;
    }

    if (-1 == pipe(fd)) 
    {
        perror("pipe");
        return errno;
    }

    if(v)
    {
        printf("Pipe was creates #read- %d, #write- %d.\n", fd[READ], fd[WRITE]);
    }

    childPid = fork();

    if(childPid < 0)
    {
        perror("fork");
        return errno;
    }
    else if(childPid > 0)
    {
        close(fd[READ]);

        if(v)
        {
            printf("Producer Created\n");
        }

        for(i = 0 ; i < n ; ++i)
        {
            len = sprintf(messageWrite, "Message Number %d\n", i+1);
            
            usleep(ProducerSleep);
            
            if(v)
            {
                printf("Producer Woke-Up\n");
            }

            write(fd[WRITE], messageWrite, len - 1);

            if(v)
            {
                printf("Producer wrote %s\n", messageWrite);
            }   
        }

        if(v)
        {
            printf("Producer Exit\n");
        }

        close(fd[WRITE]);

        wait(NULL);
    }
    else if(childPid == 0)
    {
        close(fd[WRITE]);

        if(v)
        {
            printf("Consumer Created\n");
        }

        while(0 < (len = read(fd[READ], messageRead, s)))
        {
            if(v)
            {
                messageRead[len] = '\0';
                printf("Producer read %s\n", messageRead);
            } 

            usleep(ConsumerSleep);
            
            if(v)
            {
                printf("Consumer Woke-Up\n");
            }

        }

        close(fd[READ]);

        if(v)
        {
            printf("Consumer Exit\n");
        }
    }


   

    return 0;    
}