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
		_c = static_cast<char>(_c + m_adv);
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
