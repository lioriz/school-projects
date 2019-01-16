#include <string>
#include "ConfigFileReader.h"
/*	
basic config:

ID
room=ROOM
floor=FLOOR
type=TYPE
log=LOG(optional)
config=CONFIG(optional)
*/
//config line: id|room|floor|type|log|config
ConfigReader::ConfigReader(const std::string& file)
{
	m_file.open(file.c_str(), std::ios::out);
}


bool ConfigReader::Read(std::string& configLine)
{
	std::string line;
	size_t pos;
	
	if(!m_file.good())
	{
		return false; 
	}
	
	std::getline(m_file, line);
	
	if(!m_file.good())
	{
		return false; 
	}
	
	configLine = line;
	
	std::getline(m_file, line);
	
	while(line != "" && m_file.good())
	{
		pos = line.find_first_of("=");

		configLine += "|";
		configLine += line.substr(pos + 1);

		std::getline(m_file, line);
	}
	
	return true;
}


void ConfigReader::Close()
{
	m_file.close();
}

//	istream m_file;	





