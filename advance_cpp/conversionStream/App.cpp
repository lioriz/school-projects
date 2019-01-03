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
    
    while((opt = getopt(argc, argv, "s:d:c:")) != -1)
    {
        switch(opt)
        {
            case 's':
                if(!strcmp(optarg, "console"))
                {	
                	m_source = SourceFactory::GetSource(SourceFactory::KEY_SOURCE, optarg);
                }
                else
                {
                	m_source = SourceFactory::GetSource(SourceFactory::FILE_SUORCE, optarg);
                }
                break;
                
            case 'd':
                if(!strcmp(optarg, "console"))
                {	
                	m_dest = DestFactory::GetDest(DestFactory::SCREAN_DEST, optarg) ;
                }
                else
                {
                	m_dest = DestFactory::GetDest(DestFactory::FILE_DEST, optarg);
                }
                break;
                
            case 'c':
            	m_convert = ConvertionFactory::GetConv(optarg); 
                break;
                
        }
    }
	
	if(!m_dest)
	{
		m_dest = DestFactory::GetDest(DestFactory::SCREAN_DEST, "");
	}
	
	if(!m_source)
	{
		m_source = SourceFactory::GetSource(SourceFactory::KEY_SOURCE, "");
	}
}

App::App(int argc, char* argv[])
{
	m_dest = 0;
	m_source = 0;
	ConverInit(argc, argv);
}
	

void App::AppConvert()
{
	std::string str;
	
	do
	{
		m_source->Read(str);
		str = m_convert->Convert(str);
		m_dest->Write(str);
	}while(str != "");
}
