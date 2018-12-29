#include <stdio.h>
#include <iostream>
#include <fstream>

#include "mu_test.h" 
#include "SourceI.h"
#include "FileSource.h"
#include "KeybordSource.h"

UNIT(FILESOURCE)

    std::ifstream file("test.txt");
    FileSource sFile(file);
    std::string str;
    
    do
    {
    	str = sFile.Read();	
    }
    while(str != "");
    
    ASSERT_THAT(str == "");  

END_UNIT

UNIT(KEYBORDSOURCE)

    KeybordSource key;
    std::string str;
    
    do
    {
    	std::cout << "enter line" << std::endl;
    	str = key.Read();	
    	std::cout << str << std::endl;
    }
    while(str != "");
    
    ASSERT_THAT(str == "");  

END_UNIT


TEST_SUITE(start test)
	
	TEST(FILESOURCE)
	TEST(KEYBORDSOURCE)
	
END_SUITE
