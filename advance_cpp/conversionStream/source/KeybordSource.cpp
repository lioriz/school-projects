#include <iostream>
#include "KeybordSource.h"

std::string KeybordSource::Read()
{
	std::string str;
	
	std::getline(std::cin, str);
	
	if(std::cin.fail())
	{
		return "";
	}
	
	return str;
}

