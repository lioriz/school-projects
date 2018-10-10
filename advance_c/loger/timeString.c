#include <time.h>
#include <stdio.h>

#include "timeString.h"

#define MAXWORD 100
#define COUNT_START 1900
#define MONTH_START 1
#define NANO_SEC(NANO) (NANO) / 10000 
#define TIME_ZONE 3

char* GetTime(char* _time)
{
	struct tm* TheTime;
	time_t rawtime;
	
  	time(&rawtime);

  	TheTime = gmtime(&rawtime);

	sprintf(_time, "%d-%d-%d %d:%d:%d ", TheTime->tm_year + COUNT_START, TheTime->tm_mon + MONTH_START, TheTime->tm_mday, 	TheTime->tm_hour + TIME_ZONE, TheTime->tm_min, TheTime->tm_sec);

	
	
	

	return _time;
}

/* 

this lines will show the micro sec
BUG could not show this with the -ansi flag
#########################################
#pragma GCC diagnostic error "-Wimplicit-function-declaration"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wimplicit-function-declaration"

	struct timespec* NanoSec;

	clock_gettime(&rawtime, &NanoSec);

	sprintf(_time, "%d-%d-%d %d:%d:%d.%3ld ", TheTime->tm_year + COUNT_START, TheTime->tm_mon + MONTH_START, TheTime->tm_mday, TheTime->tm_hour + TIME_ZONE, TheTime->tm_min, TheTime->tm_sec, NANO_SEC(NanoSec->tv_nsec));




#pragma GCC diagnostic pop
#########################################


*/


