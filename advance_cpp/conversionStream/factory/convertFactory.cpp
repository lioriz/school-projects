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
	size_t found = _str.find_first_of(",");
	std::string from, to;
	
	while (found != std::string::npos)
	{
		return new WordConversion(from, to);
	}
	
	from = _str.substr(0, found);
	to = _str.substr(found + 1);
	
	return new WordConversion(from, to);
}

ConversionI* Char_Advance(const std::string& _str)
{
	return new CharAdvance(atoi(_str.c_str()));
}							

ConversionI* Char_Conversion(const std::string& _str)
{
	if(_str.size() != 3)
	{
		return new CharConversion(0, 0);
	}
	return new CharConversion(_str[0], _str[2]);
}




ConversionI* ConvertionFactory::GetConv(ConvertionFactory::ConvertType _type, const std::string& _str) const
{
	ConversionI* conver;
	
	switch(_type)
	{
		case WORD_CONVERTION:
			conver = Word_Convertion(_str); 
			break;
		case CHAR_ADVANCE:
			conver = Char_Advance(_str);
			break;
		case CHAR_CONVERSION:
			conver = Char_Conversion(_str);
			break;
		case LOWER:
			conver = new Lower();
			break;
		case UPPER:
			conver = new Upper();
			break;
		default:
			conver = NULL;
			break;
	}
	
	return conver;
}	
