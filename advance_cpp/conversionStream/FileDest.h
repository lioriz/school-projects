#ifndef __FILEDEST_H__
#define __FILEDEST_H__

#include <fstream>

#include "DestinationI.h"

class FileDest: DestinationI
{
public:
	virtual FileDest(const ofstream& _file);
	virtual void Write(const &string  _str);
	
private:
	const ofstream& m_file;
};

#endif // __FILEDEST_H__
