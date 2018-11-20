
#include "Message.h"

Message* Message_Create(char* _fileName, char* _projId)
{
    return NULL;
}


Message* Message_Destroy(char* _fileName, char* _projId);

int Message_Send(Message* _message, unsigned long _chanel, void* _contex)
{
    return 0;
}

int Message_Receive(Message* _message, unsigned long _chanel, void** _contex);

int Message_GetChanel(Message* _message, unsigned long* _chanel);