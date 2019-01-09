#include <stdlib.h>

#include "convertFactory.h"
#include "WordConversion.h"
#include "CharAdvance.h"
#include "CharConversion.h"
#include "Lower.h"
#include "Upper.h"
#include "ConvContainer.h"

ConversionI* Word_Convertion(const std::string& _str)
{
	size_t found1, found2;
	std::string from, to;
	
	found1 = _str.find_first_of(",");
	if(found1 == std::string::npos)
	{
		return new WordConversion(from, to);
	}
	
	found2 = _str.find_first_of(",", found1 + 1);
	if(found2 == std::string::npos)
	{
		return new WordConversion(from, to);
	}
	
	from = _str.substr(0, found1);
	to = _str.substr(found1 + 1, found2 - found1 - 1);
	
	return new WordConversion(from, to);
}

ConversionI* Char_Advance(const std::string& _str)
{
	return new CharAdvance(atoi(_str.c_str()));
}							

ConversionI* Char_Conversion(const std::string& _str)
{
	if(_str[1] != ',')
	{
		return new CharConversion(0, 0);
	}
		
	return new CharConversion(_str[0], _str[2]);
}

ConversionI* ConvertionFactory::GetConv(const std::string& _str)
{
	ConvContainer* cont = new ConvContainer;
	size_t pos = 0;
	std::string str;
	
	pos = _str.find_first_of(":");

	while(pos != std::string::npos)
	{
		switch(_str[++pos])
		{
			case 'w':
				str = _str.substr(pos + 1);
				cont->PushBack(Word_Convertion(str)); 
				break;
			case 'a':
				str = _str.substr(pos + 1);
				cont->Add(Char_Advance(str));
				break;
			case 'c':
				str = _str.substr(pos + 1);
				cont->Add(Char_Conversion(str));
				break;
			case 'l':
				cont->Add(new Lower());
				break;
			case 'u':
				cont->Add(new Upper());
				break;
		}
		
		pos = _str.find_first_of(":", pos);
	}
	
	return cont;
}	
