#include <ctype.h>
#include <algorithm>

#include "Lower.h"

class LowerFunc
{
public:
	void operator()(char& _c);
};

void LowerFunc::operator()(char& _c)
{
	_c = (char)tolower(_c);
}

//#################################################################################3


std::string Lower::Convert(const std::string& _str)
{
	std::string str = _str;
	
	for_each (str.begin(), str.end(), LowerFunc());

	return str;
}


