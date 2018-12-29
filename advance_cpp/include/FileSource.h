#ifndef __FILESOURCE_H__
#define __FILESOURCE_H__

#include <fstream>
#include "SourceI.h"
#include "Uncopible.h"

class FileSource: public SourceI//, private Uncopible
{
public:
	explicit FileSource(std::ifstream& _file);
	virtual std::string Read();

private:
	std::ifstream& m_file;
};

#endif // __FILESOURCE_H__
