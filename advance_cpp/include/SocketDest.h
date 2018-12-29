#ifndef __SOCKETDEST_H__
#define __SOCKETDEST_H__

#include "DestinationI.h"

class SocketDest: public DestinationI
{
public:
	virtual SocketDest(int _sock);
	virtual void Write(const std::string&  _str);
	
private:
	int 	m_sock;
};

#endif // __SOCKETDEST_H__
