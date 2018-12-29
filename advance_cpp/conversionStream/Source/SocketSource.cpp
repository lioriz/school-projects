#ifndef __SOCKETSOURCE_H__
#define __SOCKETSOURCE_H__

#include "SourceI.h"

class SocketSource: public SourceI
{
public:
	explicit virtual SocketSource(int _sock);
	virtual std::string Read();
	
private:
	int m_sock;
};

#endif // __SOCKETSOURCE_H__
