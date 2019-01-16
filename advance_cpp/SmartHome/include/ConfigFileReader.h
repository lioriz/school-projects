#ifndef __CONFIGFILEREADER_H__
#define __CONFIGFILEREADER_H__

#include <fstream>

class ConfigReader
{
public:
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
	ConfigReader(const std::string& file);
	bool Read(std::string& configLine);
	void Close();

private:
	std::ifstream m_file;	
};

#endif // __CONFIGFILEREADER_H__
