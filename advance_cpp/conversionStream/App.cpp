#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 500
#endif

#include <unistd.h>
#include <string.h>
#include <iostream>

#include "App.h"
#include "sourceFactory.h"
#include "destFactory.h"
#include "convertFactory.h"

App::~App()
{
	delete m_source;
	delete m_dest;
	//memory leak in convert container
}

void App::ConverInit(int argc, char* argv[])
{
    int opt = 0;
    
    ConvertionFactory cFact;
    SourceFactory sFact;
    DestFactory dFact;
    
    while((opt = getopt(argc, argv, "s:d:w:a:c:lu")) != -1)
    {
        switch(opt)
        {
            case 's':
                if(!strcmp(optarg, "console"))
                {	
                	m_source = sFact.GetSource(SourceFactory::KEY_SOURCE, optarg);
                }
                else
                {
                	m_source = sFact.GetSource(SourceFactory::FILE_SUORCE, optarg);
                }
                break;
                
            case 'd':
                if(!strcmp(optarg, "console"))
                {	
                	m_dest = dFact.GetDest(DestFactory::SCREAN_DEST, optarg) ;
                }
                else
                {
                	m_dest = dFact.GetDest(DestFactory::FILE_DEST, optarg);
                }
                break;
                
            case 'w':
            	m_convert.AddConvertor(cFact.GetConv(ConvertionFactory::WORD_CONVERTION, optarg)); 
                break;
                
            case 'a':
				m_convert.AddConvertor(cFact.GetConv(ConvertionFactory::CHAR_ADVANCE, optarg)); 
                break;
                
            case 'c':
                m_convert.AddConvertor(cFact.GetConv(ConvertionFactory::CHAR_CONVERSION, optarg)); 
                break;
                
            case 'l':
                 m_convert.AddConvertor(cFact.GetConv(ConvertionFactory::LOWER, "")); 
                break;
                
            case 'u':
                m_convert.AddConvertor(cFact.GetConv(ConvertionFactory::UPPER, "")); 
                break;
                
        }
    }
}

App::App(int argc, char* argv[])
{
	m_dest = 0;
	m_source = 0;
	ConverInit(argc, argv);
	
	if(!m_dest)
	{
		throw;
	}
	
	if(!m_source)
	{
		throw;
	}
}
	

void App::AppConvert()
{
	std::string str;
	
	do
	{
		m_source->Read(str);
		str = m_convert.Convert(str);
		m_dest->Write(str);
	}while(str != "");
}
	
//	SourceI* m_source;
//	ConversionI* m_convert;
//	DestinationI* m_dest;
