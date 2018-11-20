#ifndef __MESSAGE_H__
#define __MESSAGE_H__

/** 
 * @brief Message ADT. 
 * @author Lior Izrael (lioriz888@gmail.com)
 */ 

#include <unistd.h>
#include <sys/types.h>

typedef struct Message Message;

Message* Message_Create(char* _fileName, char* _projId);

Message* Message_Destroy(char* _fileName, char* _projId);

int Message_Send(Message* _message, unsigned long _chanel, void* _contex);

int Message_Receive(Message* _message, unsigned long _chanel, void** _contex);

int Message_GetChanel(Message* _message, unsigned long* _chanel);


#endif /*__MESSAGE_H__*/
