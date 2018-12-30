//#ifndef _XOPEN_SOURCE
//#define _XOPEN_SOURCE 500
//#endif

//#include <unistd.h>
#include <iostream>
#include <string>
#include <fstream>

#include "App.h"
#include "WordConversion.h"
#include "CharAdvance.h"
#include "CharConversion.h"
#include "Lower.h"
#include "Upper.h"
#include "FileDest.h"
#include "ScreanDest.h"
#include "SourceI.h"
#include "FileSource.h"
#include "KeybordSource.h"

App::~App()
{
	delete m_source;
	delete m_dest;
	//memory leak in convert container
}

void App::ConverInit(int argc, char* argv[])
{

/*
    int opt = 0;
    
    
    while((opt = getopt(argc, argv, "s:d:waclu")) != -1)
    {
        switch(opt)
        {
            case 'w':
            	WordConversion* convW = new WordConversion("aa", "bb"); 
                break;
            case 'a':
				CharAdvance* convA = new CharAdvance(2);
                break;
            case 'c':
                CharConversion* convC = new CharConversion('a', 'b');
                break;
            case 'l':
                Lower* convL = new Lower;
                break;
            case 'u':
                Upper* convL = new Upper;
                break;
            case 's':
                if(optarg == "file");
                {
                	ifstream filein("textin.txt");
                	m_source = new FileSource(file);
                }
                else
                {
                	m_source = new KeybordSource;
                }
                break;
            case 's':
                _info->m_eofMessage = 1;
                break;
            default:
                std::cout << "invalid input." << _argv[0] << std::endl;
                break;
        }
    }
*/
    WordConversion* convW = new WordConversion("test", " success "); 
    Lower* convL = new Lower;
    CharConversion* convC = new CharConversion('a', 'e');
    
    m_convert.AddConvertor(convW);
    m_convert.AddConvertor(convL);
    m_convert.AddConvertor(convC);

	m_fileIn = open("test.txt", std::ifstream::std::in);
	
	m_source = new FileSource(m_fileIn);
	m_dest = new ScreanDest;
}

App::App(int argc, char* argv[])
{
	if(argc < 3)
	{
		std::cout << "invalid input, expect: source convert1... dest" << std::endl;
	}
	
	ConverInit(argc, argv);
}
	

void App::AppConvert()
{
	std::string str;
	
	do
	{
		str = m_source->Read();
		str = m_convert.Convert(str);
		m_dest->Write(str);
	}while(str != "");
}
	
//	SourceI* m_source;
//	ConversionI* m_convert;
//	DestinationI* m_dest;
