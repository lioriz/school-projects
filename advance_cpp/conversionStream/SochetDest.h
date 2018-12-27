#ifndef __SOCKETDEST_H__
#define __SOCKETDEST_H__

#include "DestinationI.h"

class SocketDest: DestinationI
{
public:
	virtual SocketDest(int _sock);
	virtual void Write(const &string _str);
	
private:
	int 	m_sock;
};

#endif // __SOCKETDEST_H__
