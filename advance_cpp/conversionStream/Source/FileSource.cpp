#include <fstream>

#include "FileSource.h"

FileSource::FileSource(const char* _file)
{						
	m_file.open(_file, std::ifstream::in);
}


void FileSource::Read(std::string& str)
{
	std::getline(m_file, str);
}

