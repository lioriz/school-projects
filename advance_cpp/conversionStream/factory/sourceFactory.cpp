#include "FileSource.h"
#include "KeybordSource.h"
#include "sourceFactory.h"

SourceI* SourceFactory::GetSource(SourceFactory::SourceType _type, const std::string& _str) const
{
	SourceI* source;
	
	switch(_type)
	{
		case SourceFactory::FILE_SUORCE:
			source = new FileSource(_str);
			break;	
	
		case SourceFactory::KEY_SOURCE:
			source = new KeybordSource;
			break;
			
		default:
			source = new KeybordSource;
			break;
	}
	
	return source;
}
