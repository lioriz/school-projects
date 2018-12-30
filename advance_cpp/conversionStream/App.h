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
	std::ifstream m_fileIn;
	DestinationI* m_dest;
	std::ofstream m_fileOut;
	
private:
	void ConverInit(int argc, char* argv[]);
};

#endif //__APP_H__
