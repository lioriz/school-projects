#include <stdlib.h>
#include <iostream>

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
	std::string str, from, to;
	
	str = _str.substr(2);
	
	found1 = str.find_first_of(",");
	if(found1 == std::string::npos)
	{
		return new WordConversion(from, to);
	}
	
	found2 = str.find_first_of(",", found1 + 1);
	if(found2 == std::string::npos)
	{
		return new WordConversion(from, to);
	}
	
	from = str.substr(0, found1);
	to = str.substr(found1 + 1, found2 - found1 - 1);
	
	return new WordConversion(from, to);
}

ConversionI* Char_Advance(const std::string& _str)
{
	std::string str;
	
	str = _str.substr(2);
	
	return new CharAdvance(atoi(str.c_str()));
}							

ConversionI* Char_Conversion(const std::string& _str)
{
	std::string str;
	
	str = _str.substr(2);
	
	if(str.size() != 3)
	{
		return new CharConversion(0, 0);
	}
	return new CharConversion(str[0], str[2]);
}

ConversionI* ConvertionFactory::GetConv(const std::string& _str)
{
	ConvContainer* cont = new ConvContainer;
	size_t pos = 0;
	
	pos = _str.find_first_of(":");

	while(pos != std::string::npos)
	{
		std::cout << pos << std::endl;
		
		switch(_str[++pos])
		{
			case 'w':
				cont->PushBack(Word_Convertion(_str)); 
				break;
			case 'a':
				cont->Add(Char_Advance(_str));
				break;
			case 'c':
				cont->Add(Char_Conversion(_str));
				break;
			case 'l':
				std::cout << "l" << std::endl;
				cont->Add(new Lower());
				break;
			case 'u':
				std::cout << "u" << std::endl; 
				cont->Add(new Upper());
				break;
		}
		
		pos = _str.find_first_of(":", pos);
	}
	
	return cont;
}	
