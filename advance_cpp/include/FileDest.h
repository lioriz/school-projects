#ifndef __FILEDEST_H__
#define __FILEDEST_H__

#include <fstream>

#include "DestinationI.h"

class FileDest: public DestinationI
{
public:
	FileDest(const std::string& _file);
	virtual void Write(const std::string&  _str);
	
private:
	std::ofstream m_file;
};

#endif // __FILEDEST_H__
