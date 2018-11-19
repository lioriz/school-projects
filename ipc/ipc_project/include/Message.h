#ifndef __MESSAGE_H__
#define __MESSAGE_H__

/** 
 * @brief Message ADT. 
 * @author Lior Izrael (lioriz888@gmail.com)
 */ 

#include <unistd.h>
#include <sys/types.h>

typedef struct Message Message;

Message* Message_Create(pid_t _proccessId);

#endif /*__MESSAGE_H__*/
