#ifndef __CONVCONTAINER_H__
#define __CONVCONTAINER_H__

#include <ConversionI.h>
#include <vector>

class ConvContainer: ConversionI
{
public:
	virtual string Convert(const &string _str);
	virtual void AddConvertor(const ConversionI* conver);
	
private:
	vector<const ConversionI*> m_container;
};

#endif // __CONVCONTAINER_H__
