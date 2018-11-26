#ifndef __MESSAGE_H__
#define __MESSAGE_H__

/** 
 * @brief Message ADT. 
 * @author Lior Izrael (lioriz888@gmail.com)
 */ 

#include <unistd.h>
#include <sys/types.h>

typedef struct Message Message;

/*
    Max message size 1024 byte.
*/
typedef struct 
{
    long    m_chanel;           /*message chanel*/
    long    m_size;             /*actual message size*/
    char    m_context[1024];     /*message contex, max size of 1024 byte*/
} Msgbuf;


/**  
 * @brief Create the Message.   
 * @param[in]       _fileName       -   file name for the ipc key.
 * @param[in]       _projId         -   project ID for the ipc key. 
 * @return          Message*        -   on success.
 * @retval          NULL            -   on failior. 
 *
 */
Message* Message_Create(const char* _fileName, int _projId);

/**  
 * @brief Destroy the Message.   
 * @param[in]       _message        -   pointer to message.
 * @return          void.
 *
 */
void Message_Destroy(Message* _message);

/**  
 * @brief Send message.   
 * @param[in]       _msqid          -   message ID.
 * @param[in]       _send           -   message to send.
 * @param[in]       _flag           -   send flag, 0 for wait, IPC_NOWAIT for no wait.
 * @return          0               -   on success.
 * @retval          -1              -   on failior. 
 *
 */
int Message_Send(int _msqid, Msgbuf* _send, int _flag);

/**  
 * @brief Receive message.   
 * @param[in]       _msqid          -   message ID.
 * @param[in]       _chanel         -   chanel to receive the message in. 
 * @param[in]       _receive        -   message to receive.
 * @param[in]       _flag           -   send flag, 0 for wait, IPC_NOWAIT for no wait.
 * @return          0               -   on success.
 * @retval          -1              -   on failior. 
 *
 */         
int Message_Receive(int _msqid, unsigned long _chanel, Msgbuf* _receive, int _flag);

/**  
 * @brief Give unique chanel to send and receive message in.   
 * @param[in]       _message        -   pointer to message.
 * @return          chanel number   -   on success(start from one).
 * @retval          0              -   on failior. 
 *
 */
long  Message_GetChanel(Message* _message);


/**  
 * @brief Give message id.   
 * @param[in]       _message        -   pointer to message.
 * @return          message id      -   on success.
 * @retval          0               -   on failior. 
 *
 */
int Message_GetID(Message* _message);


#endif /*__MESSAGE_H__*/
