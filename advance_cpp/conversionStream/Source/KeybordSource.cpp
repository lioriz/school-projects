#include <iostream>
#include "KeybordSource.h"

bool KeybordSource::Read(std::string& str)
{
	std::getline(std::cin, str);
	
	if(str == "")
	{
		return false;
	}
	
	return true;
}

