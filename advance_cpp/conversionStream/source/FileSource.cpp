#include "FileSource.h"

FileSource::FileSource(std::ifstream& _file):
m_file(_file)
{
}


std::string FileSource::Read()
{
	std::string str;
	
	std::getline(m_file, str);
	
	if(m_file.fail())
	{
		return "";
	}
	
	return str;
}

