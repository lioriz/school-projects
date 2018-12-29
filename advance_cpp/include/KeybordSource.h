#ifndef __KEYBORDSOURCE_H__
#define __KEYBORDSOURCE_H__

#include "SourceI.h"

class KeybordSource: public SourceI
{
public:
	virtual std::string Read();
private:
	
};

#endif // __KEYBORDSOURCE_H__
