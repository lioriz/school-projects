#include "CharAdvance.h"

#include <algorithm>

class Advance
{
public:
	Advance(size_t _adv);
	void operator()(char& _c);
	
private:
	size_t m_adv;
};

Advance::Advance(size_t _adv)
{
	m_adv = _adv;
}

void Advance::operator()(char& _c)
{
	if( _c != ' ')
	{
		for(size_t i =0 ; i < m_adv ; ++i)
		{
			++_c;
		}
	}
}

//#################################################################################3


CharAdvance::CharAdvance(size_t _adv)
{
	m_adv = _adv;
}
std::string CharAdvance::Convert(const std::string& _str)
{
	std::string str = _str;
	
	for_each (str.begin(), str.end(), Advance(m_adv));

	return str;
}
