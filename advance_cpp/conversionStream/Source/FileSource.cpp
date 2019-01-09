#include "FileSource.h"

FileSource::FileSource(const std::string& _file)
{						
	m_file.open(_file.c_str(), std::ifstream::in);
}


bool FileSource::Read(std::string& str)
{
	std::getline(m_file, str);
	
	if(m_file.fail())
	{
		return false;
	} 
	
	return true;
}

