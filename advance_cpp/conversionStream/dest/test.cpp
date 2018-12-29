#include <stdio.h>
#include <iostream>
#include <fstream>

#include "mu_test.h" 
#include "FileDest.h"
#include "ScreanDest.h"

UNIT(FILEDEST)
	std::ofstream file("test.txt");
    FileDest dFile(file);
    
    dFile.Write("line 1");
    dFile.Write("line 2");
    dFile.Write("line 3");
    dFile.Write("line 4");
    
END_UNIT

UNIT(SCREANDEST)
    ScreanDest scr;
    
    scr.Write("line 1");
    scr.Write("line 2");
    scr.Write("line 3");
    scr.Write("line 4");
    
END_UNIT


TEST_SUITE(start test)
	
	TEST(FILEDEST)
	TEST(SCREANDEST)
	
END_SUITE
