#include <cstring>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#include "EventMessage.h"

typedef struct  
{
    long m_chanel;
    char m_time[64];
    char m_data[128];
    char m_type[64];
    char m_floor[64];
    char m_room[64];
}Msgbuf;

bool EventMessage::Init(const std::string& path, int id)
{
    key_t key;
	
	key = ftok(path.c_str(), id);
	
	if(key == -1)
	{
		return false;
	}

    m_msid = msgget(key, 0666 | IPC_CREAT);
	
	if(m_msid == -1)
	{
		return false;
	}
	
	return true;
}

bool EventMessage::Send(const Event& event)
{
	Msgbuf msg;
	size_t len;

	msg.m_chanel = 1;
	
	len = ( event.GetTime() ) 			.copy(msg.m_time, 63);
	msg.m_time[len] = 0;

	len = ( event.GetData() ) 			.copy(msg.m_data, 127);
	msg.m_data[len] = 0;

	len = ( event.GetKey().GetType() ) 	.copy(msg.m_type, 63);
	msg.m_type[len] = 0;

	len = ( event.GetKey().GetFloor() ) .copy(msg.m_floor, 63);
	msg.m_floor[len] = 0;

	len = ( event.GetKey().GetRoom() ) 	.copy(msg.m_room, 63);
	msg.m_room[len] = 0;
	
	if(msgsnd(m_msid, &msg, sizeof(msg), 0) == -1)
	{
		return false;
	}

	return true;
}

bool EventMessage::Receive(Event& event)
{
	Msgbuf msg;
	
	if(msgrcv(m_msid, &msg, sizeof(msg), 1, 0) == -1) 
	{
            return false;
    }
    
    event.SetTime(msg.m_time);
	event.SetData(msg.m_data);
	
	EventKey key;
	key = event.GetKey();
	
	key.SetType(msg.m_type);
	key.SetFloor(msg.m_floor);
	key.SetRoom(msg.m_room);
	
	event.SetKey(key);
    
    return true;
}
	
