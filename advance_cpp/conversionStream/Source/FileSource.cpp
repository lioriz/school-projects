#include "FileSource.h"

FileSource::FileSource(const std::string& _file)
{						
	m_file.open(_file.c_str(), std::ifstream::in);
}


void FileSource::Read(std::string& str)
{
	std::getline(m_file, str);
}

