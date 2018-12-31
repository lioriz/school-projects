#include "FileDest.h"

FileDest::FileDest(const std::string& _file)
{
	m_file.open(_file.c_str(), std::fstream::out);
}

void FileDest::Write(const std::string&  _str)
{
	m_file << _str << std::endl;;	
}
	
