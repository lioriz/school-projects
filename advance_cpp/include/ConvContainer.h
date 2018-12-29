#ifndef __CONVCONTAINER_H__
#define __CONVCONTAINER_H__

#include "ConversionI.h"
#include <vector>

class ConvContainer: public ConversionI
{
public:
	virtual std::string Convert(const std::string& _str);
	virtual void AddConvertor(ConversionI* conver);
	
private:
	std::vector<ConversionI*> m_container;
};

#endif // __CONVCONTAINER_H__
