#ifndef __CONVCONTAINER_H__
#define __CONVCONTAINER_H__

#include <vector>

#include "ConversionI.h"

class ConvContainer: public ConversionI
{
public:
	virtual std::string Convert(const std::string& _str);
	virtual void Add(ConversionI* conver);
	virtual void PushBack(ConversionI* conver);
	
private:
	std::vector<ConversionI*> m_container;
};

#endif // __CONVCONTAINER_H__
