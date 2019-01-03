#include <algorithm>

#include "ConvContainer.h"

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

void DeleteFunc(ConversionI* conver)
{
	delete conver;
}

//#################################################################################3

ConvContainer::~ConvContainer()
{
	for_each (m_container.begin(), m_container.end(), DeleteFunc);
}

void ConvContainer::PushBack(ConversionI* conver)
{
	m_container.push_back(conver);
}


void ConvContainer::Add(ConversionI* conver)
{
	m_container.insert(m_container.begin(), conver);
}

std::string ConvContainer::Convert(const std::string& _str)
{
	std::string str = _str;
	
	for_each (m_container.begin(), m_container.end(), ContainerFunc(str));

	return str;
}
