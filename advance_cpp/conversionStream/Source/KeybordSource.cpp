#include <iostream>
#include "KeybordSource.h"

void KeybordSource::Read(std::string& str)
{
	std::getline(std::cin, str);
}

