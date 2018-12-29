#include <ctype.h>
#include <algorithm>

#include "Upper.h"

class UpperFunc
{
public:
	void operator()(char& _c);
};

void UpperFunc::operator()(char& _c)
{
	_c = (char)toupper(_c);
}

//#################################################################################3


std::string Upper::Convert(const std::string& _str)
{
	std::string str = _str;
	
	for_each (str.begin(), str.end(), UpperFunc());

	return str;
}


