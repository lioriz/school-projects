#ifndef __FILESOURCE_H__
#define __FILESOURCE_H__

#include <string>
#include <fstream>
#include "SourceI.h"
#include "Uncopible.h"

class FileSource: public SourceI//, private Uncopible
{
public:
	explicit FileSource(const std::string& _file);
	virtual bool Read(std::string& str);

private:
	std::ifstream m_file;
};

#endif // __FILESOURCE_H__
