#ifndef __SOCKETSOURCE_H__
#define __SOCKETSOURCE_H__

#include "SourceI.h"

class SocketSource: SourceI
{
public:
	explicit virtual SocketSource(int _sock);
	virtual string Read();
	
private:
	int m_sock;
};

#endif // __SOCKETSOURCE_H__
