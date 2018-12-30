#include "FileDest.h"

FileDest::FileDest(const char* _file)
{
	m_file.open(_file, std::fstream::out);
}

void FileDest::Write(const std::string&  _str)
{
	m_file << _str << std::endl;;	
}
	
