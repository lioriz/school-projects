#include "FileDest.h"

FileDest::FileDest(std::ofstream& _file):
m_file(_file)
{
}

void FileDest::Write(const std::string&  _str)
{
	m_file << _str;	
}
	
