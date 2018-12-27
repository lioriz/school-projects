#ifndef __SOURCEI_H__
#define __SOURCEI_H__

class SourceI
{
public:
	virtual ~SourceI() = 0;
	virtual string Read() = 0;
};

#endif // __SOURCEI_H__
