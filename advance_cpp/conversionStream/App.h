#ifndef __APP_H__
#define __APP_H__

#include <string>

#include "SourceI.h"
#include "DestinationI.h"
#include "ConvContainer.h"

class App
{
public:
	App(int argc, char* argv[]);
	~App();
	void AppConvert();
	
private:
	SourceI* m_source;
	ConvContainer m_convert;
	DestinationI* m_dest;
	
private:
	void ConverInit(int argc, char* argv[]);
};

#endif //__APP_H__
