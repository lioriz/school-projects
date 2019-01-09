#include <stdio.h>
#include <iostream>
#include <fstream>

#include "mu_test.h" 
#include "SourceI.h"
#include "FileSource.h"
#include "KeybordSource.h"

UNIT(FILESOURCE)

    FileSource sFile("test.txt");
    std::string str;
    
    while(sFile.Read(str))
    {
    	std::cout << str << std::endl;
    }
    
    ASSERT_THAT(str == "");  

END_UNIT

UNIT(KEYBORDSOURCE)

    KeybordSource key;
    std::string str;
    
    std::cout << "enter line" << std::endl;
    
    while(key.Read(str))
    {
    	std::cout << str << std::endl;
    	std::cout << "enter line" << std::endl;
    }
    
    ASSERT_THAT(str == "");  

END_UNIT


TEST_SUITE(start test)
	
	TEST(FILESOURCE)
	TEST(KEYBORDSOURCE)
	
END_SUITE
