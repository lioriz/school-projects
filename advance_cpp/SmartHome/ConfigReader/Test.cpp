#include <iostream>
#include <stdio.h>
#include "mu_test.h" 

#include "ConfigFileReader.h"

UNIT( file )
	
	ConfigReader config("config.txt");
	std::string line;
	
	if(config.Read(line))
	{
		std::cout << line << std::endl;
		ASSERT_THAT( line == "ID1|ROOM1|FLOOR1|TYPE1|LOG1|CONFIG1" );
	}
	
	if(config.Read(line))
	{
		std::cout << line << std::endl;
		ASSERT_THAT( line == "ID2|ROOM2|FLOOR2|TYPE2|LOG2|CONFIG2" );
	}
	
	if(config.Read(line))
	{
		std::cout << line << std::endl;
		ASSERT_THAT( line == "ID3|ROOM3|FLOOR3|TYPE3||CONFIG3" );
	}
	
	if(config.Read(line))
	{
		std::cout << line << std::endl;
		ASSERT_THAT( line == "ID1|ROOM1|FLOOR1|TYPE1|LOG1|CONFIG1" );
	}
    

END_UNIT


TEST_SUITE(start test)
	
	TEST( file )

END_SUITE
