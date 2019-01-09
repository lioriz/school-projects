#ifndef __SOURCEI_H__
#define __SOURCEI_H__

#include <string>

class SourceI
{
public:
	virtual ~SourceI() = 0;
	virtual bool Read(std::string& str) = 0;
};

#endif // __SOURCEI_H__
