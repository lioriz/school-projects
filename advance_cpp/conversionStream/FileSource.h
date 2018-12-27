#ifndef __FILESOURCE_H__
#define __FILESOURCE_H__

#include <ftream>
#include "SourceI.h"

class FileSource: SourceI //uncopible
{
public:
	explicit FileSource(const ifstream& _file);
	virtual string Read();

private:
	const ifstream& m_file;
};

#endif // __FILESOURCE_H__
