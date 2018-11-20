#ifndef __MESSAGE_H__
#define __MESSAGE_H__

/** 
 * @brief Message ADT. 
 * @author Lior Izrael (lioriz888@gmail.com)
 */ 

#include <unistd.h>
#include <sys/types.h>

typedef struct Message Message;

/**  TODO  
 * @brief Create the reader and open the file.   
 * @param[in]       _fileName       -   file name to be open.
 * @param[in]       _place          -   place in the file. 
 * @param[in]       _messageChanel  -   message chanel.
 * @param[in]       _endChanel      -   end message chanel.
 * @param[in]       _ipcFileName    -   file name for the ipc key.
 * @param[in]       _ipcProjId      -   project ID for the ipc key.
 * @return          Reader*         -   on success.
 * @retval          NULL            -   on failior. 
 *
 */
Message* Message_Create(const char* _fileName, char _projId);

/**  TODO  
 * @brief Create the reader and open the file.   
 * @param[in]       _fileName       -   file name to be open.
 * @param[in]       _place          -   place in the file. 
 * @param[in]       _messageChanel  -   message chanel.
 * @param[in]       _endChanel      -   end message chanel.
 * @param[in]       _ipcFileName    -   file name for the ipc key.
 * @param[in]       _ipcProjId      -   project ID for the ipc key.
 * @return          Reader*         -   on success.
 * @retval          NULL            -   on failior. 
 *
 */
Message* Message_Destroy(Message* _message);

/**  
 * @brief Send message.   
 * @param[in]       _message        -   pointer to message.
 * @param[in]       _chanel         -   chanel to send the message in. 
 * @param[in]       _contex         -   contex to send.
 * @param[in]       _flag           -   send flag, 0 for wait, IPC_NOWAIT for no wait.
 * @return          0               -   on success.
 * @retval          -1              -   on failior. 
 *
 */
int Message_Send(Message* _message, unsigned long _chanel, void* _contex, int _flag);

/**  
 * @brief Receive message.   
 * @param[in]       _message        -   pointer to message.
 * @param[in]       _chanel         -   chanel to receive the message in. 
 * @param[in]       _contex         -   contex to receive.
 * @param[in]       _flag           -   send flag, 0 for wait, IPC_NOWAIT for no wait.
 * @return          0               -   on success.
 * @retval          -1              -   on failior. 
 *
 */         
int Message_Receive(Message* _message, unsigned long _chanel, void** _contex, int _flag);

/**  TODO
 * @brief Create the reader and open the file.   
 * @param[in]       _fileName       -   file name to be open.
 * @param[in]       _place          -   place in the file. 
 * @param[in]       _messageChanel  -   message chanel.
 * @param[in]       _endChanel      -   end message chanel.
 * @param[in]       _ipcFileName    -   file name for the ipc key.
 * @param[in]       _ipcProjId      -   project ID for the ipc key.
 * @return          Reader*         -   on success.
 * @retval          NULL            -   on failior. 
 *
 */
unsigned long  Message_GetChanel(Message* _message);


#endif /*__MESSAGE_H__*/
