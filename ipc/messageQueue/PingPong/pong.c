#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <stdio.h> /*printf*/
#include <stdlib.h>/*exit*/
#include <errno.h>/*peror*/
#include <string.h>/*strlen*/
#include <sys/types.h>/*msg func*/
#include <sys/ipc.h>/*msg func*/
#include <sys/msg.h>/*msg func*/
#include <unistd.h>/*getpid*/

#include "PingPong.h"

#define PRINT(I) (I).m_verbose

static int MsgInit(const int _argc, char* const* _argv, PongInfo* _info)
{
    int opt = 0;
    
    _info->m_fileName = DEFULT_FILE_NAME;
    _info->m_simulation = 500000;
    _info->m_verbose = 0;

    while((opt = getopt(_argc, _argv, "vcdf:n:es:")) != -1)
    {
        switch(opt)
        {
            case 'v':
                _info->m_verbose = 1;
                break;
            case 'f':
                _info->m_fileName = optarg;
                break;
            case 's':
                _info->m_simulation = atoi(optarg) * 1000;
                break;
            default:
                printf("Usage: %s, -v -f[name of file] -s[work simulation [mSec]]]\n", _argv[0]);
                break;
        }
    }

    printf("v is %d, file name is %s, the work simulation is %d mSec\n", _info->m_verbose, _info->m_fileName, _info->m_simulation / 1000);

    return 1;
}

int main(int argc, char* argv[])
{
    My_msgbuf pong = {0, {0}}, pingMess = {0, {0}};
    int msqid, len, count = 0;
    PongInfo info;
    key_t key;

    MsgInit(argc, argv, &info);

    if(PRINT(info))
    {
        printf("Pong pid %d     init\n", getpid());
    }

    if ((key = ftok(info.m_fileName, 'A')) == -1) 
    {  /* same key as kirk.c */
        perror("ftok");
        return errno;
    }

    if(PRINT(info))
    {
        printf("Pong pid %d     key create: %d\n", getpid(), key);
    }

    if ((msqid = msgget(key, 0644)) == -1) 
    { /* connect to the queue */
        perror("msgget");
        return errno;
    }

    if(PRINT(info))
    {
        printf("Pong pid %d     message queue create, msqid: %d\n", getpid(), msqid);
    }
    
    pong.m_type = PONG_CHANNEL;

    while(msgrcv(msqid, &pingMess, sizeof(pong.m_text), (-1 * PONG_CHANNEL), 0) != -1 && strcmp(pingMess.m_text, EXIT_MESSAGE)) 
    { 
        printf("Pong pid %d receive:  %s\n", getpid(), pingMess.m_text);
        
        ++count;
        
        len = sprintf(pong.m_text, "%d %s %d", getpid(), PONG_MESSAGE, count);
        
        /* ditch newline at end, if it exists */
        if (pong.m_text[len-1] == '\n') 
        {
            pong.m_text[len-1] = '\0';
        }

        if (msgsnd(msqid, &pong, len+1, 0) == -1)/* +1 for '\0' */
        {
            perror("msgsnd");
            return errno;
        } 

        printf("Pong Send:  %s\n", pong.m_text);

        usleep(info.m_simulation);

        ++count;
    }

    printf("Pong pid %d     receive last message: \"%s\"\n", getpid(), pingMess.m_text);
    
    if(PRINT(info))
    {
        printf("Pong pid %d     send %d messages\n", getpid(), count);
        printf("Pong pid %d     pong is over\n", getpid());
    }

    return 0;
}