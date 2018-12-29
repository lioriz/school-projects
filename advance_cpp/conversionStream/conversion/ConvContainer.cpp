#include <typeinfo>
#include <algorithm>

#include "ConvContainer.h"
#include "WordConversion.h"
#include "CharAdvance.h"
#include "CharConversion.h"
#include "Lower.h"
#include "Upper.h"


class ContainerFunc
{
public:
	ContainerFunc(std::string& _str);
	void operator()(ConversionI* conver);
	
private:
	std::string& m_str;
};

ContainerFunc::ContainerFunc(std::string& _str):
m_str(_str)
{
}

void ContainerFunc::operator()(ConversionI* conver)
{
	m_str = conver->Convert(m_str);
}

//#################################################################################3


void ConvContainer::AddConvertor(ConversionI* conver)
{
	if(typeid(*conver) == typeid(WordConversion))
	{
		m_container.push_back(conver);
	}
	else
	{
 		m_container.insert(m_container.begin(), conver);
	}
}

std::string ConvContainer::Convert(const std::string& _str)
{
	std::string str = _str;
	
	for_each (m_container.begin(), m_container.end(), ContainerFunc(str));

	return str;
}
