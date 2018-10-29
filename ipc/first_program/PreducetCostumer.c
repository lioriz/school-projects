#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <stdio.h> /*printf*/
#include <string.h> /*strcmp*/
#include <stdlib.h> /*atoi*/
#include <errno.h>
#include <unistd.h>/*pause*/
#include <signal.h>/*kill, sigaction*/

#define PREDUCER_MESSAGE "preducer signal\n"
#define CONSUMER_MESSAGE "consumer signal\n"

#define SIGNAL_PRODUCER 7
#define SIGNAL_CONSUMER 8


void preducer_handler(int sig, siginfo_t *siginfo, void *contex)
{
    write(0, PREDUCER_MESSAGE, strlen(PREDUCER_MESSAGE));
    sleep(1);
}

void consumer_handler(int sig, siginfo_t *siginfo, void *contex)
{
    write(0, CONSUMER_MESSAGE, strlen(CONSUMER_MESSAGE));
    sleep(1);
    kill(siginfo->si_pid, SIGNAL_PRODUCER);
}


int optionA()
{
    struct sigaction producer;
    struct sigaction consumer;
    pid_t childPid = 0;

    producer.sa_sigaction = preducer_handler;
    producer.sa_flags = SA_SIGINFO;
    sigemptyset(&producer.sa_mask);


    consumer.sa_sigaction = consumer_handler;
    consumer.sa_flags = SA_SIGINFO;
    sigemptyset(&consumer.sa_mask);
    
    if (sigaction(SIGNAL_PRODUCER, &producer, NULL) == -1) 
    {
        perror("sigaction");
        return errno;
    }

    if (sigaction(SIGNAL_CONSUMER, &consumer, NULL) == -1) 
    {
        perror("sigaction");
        return errno;
    }

    childPid = fork();

    if(childPid < 0)
    {
        perror("fork");
        return errno;
    }
    else if(childPid > 0)
    {
        kill(childPid, SIGNAL_CONSUMER);
        
        if(pause() == -1)
        {
            perror("pause producer");
			return errno;
        }
    }
    else if(childPid == 0)
    {
        if(pause() == -1)
        {
            perror("pause consumer");
			return errno;
        }
    }
    printf("\n\nin\n\n");
    return 0;
}

int optionB()
{
    struct sigaction producer;
    struct sigaction consumer;
    pid_t childPid = 0;

    childPid = fork();

    if(childPid < 0)
    {
        perror("fork");
        return errno;
    }
    else if(childPid > 0)
    {
        producer.sa_sigaction = preducer_handler;
        producer.sa_flags = SA_SIGINFO;
        sigemptyset(&producer.sa_mask);

        if (sigaction(SIGNAL_PRODUCER, &producer, NULL) == -1) 
        {
            perror("sigaction");
			return errno;
        }

        sleep(1);/*because we need to wait until comsumer is build*/
        
        kill(childPid, SIGNAL_CONSUMER);
        
        if(pause() == -1)
        {
            perror("pause");
			return errno;
        }
    }
    else if(childPid == 0)
    {
        consumer.sa_sigaction = consumer_handler;
        consumer.sa_flags = SA_SIGINFO;
        sigemptyset(&consumer.sa_mask);

        if (sigaction(SIGNAL_CONSUMER, &consumer, NULL) == -1) 
        {
            perror("sigaction");
			return errno;
        }
        
        if(pause() == -1)
        {
            perror("pause");
			return errno;
        }
    }
    printf("\n\nin\n\n");
    return 0;
}


int OptCheck(int p, int c, int argc, char* argv[])
{
    int check = 0;

    if(p < 1 || p > 30 || p == 2 || p == 9 || p == 19)
    {
        check = 1;
        printf("\n\n1 %d \n\n", p);
    }
    else if(c < 1 || c > 30 || c == 2 || c == 9 || c == 19)
    {
        check = 1;
        printf("\n\n2\n\n");
    }
    else if(argc < 6)
    {
        check = 1;
        printf("\n\n3\n\n");
    }
    else if(argv[6] != "a" && argv[6] != "b")
    {
        check = 1;
        printf("\n\n4\n\n");
    }

    return check;
}


int main(int argc, char* argv[])
{
<<<<<<< HEAD
    int p = 0, c = 0, opt = 0;

    while((opt = getopt(argc, argv, "p:c:")) != -1)
=======
	int err = 1;
/*    int p = 0, c = 0, opt = 0;


    while(-1 != (opt = getopt(argc, argv, "p:c:")))
>>>>>>> f81ff04a5b4f42e82933779f8b6746e91d5330d2
    {
        switch(opt)
        {
            case 'p':
                p = atoi(optarg);
                break;
            case 'c':
                c = atoi(optarg);
                break;
        }
    }
 
    if(OptCheck(p, c, argc, argv))
    {
        printf("invalid input\n");
    }
<<<<<<< HEAD
    
=======
*/    
>>>>>>> f81ff04a5b4f42e82933779f8b6746e91d5330d2
    if(strcmp(argv[1],"a") == 0)
    {
        err = optionA();
        printf("\n\na\n\n");
    }
    else if(strcmp(argv[1],"b") == 0)
    {
        err = optionB();
        printf("\n\nb\n\n");
    }
    else
    {
        printf("invalid input\n");
    }
    
    return err;
}
