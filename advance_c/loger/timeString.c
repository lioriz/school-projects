#if __STDC_VERSION__ >= 199901L
#define _XOPEN_SOURCE 600
#else
#define _XOPEN_SOURCE 500
#endif /* __STDC_VERSION__ */


#include <time.h>
#include <stdio.h>

#include "timeString.h"

#define MAXWORD 100
#define COUNT_START 1900
#define MONTH_START 1
#define NANO_SEC(NANO) (NANO) / 1000000 
#define TIME_ZONE 3

char* GetTime(char* _time)
{
	struct tm* theTime;
	time_t rawtime;
	struct timespec nanoSec;
	
  	time(&rawtime);
  	theTime = gmtime(&rawtime);


	clock_gettime(CLOCK_REALTIME, &nanoSec);
	
	sprintf(_time, "%d-%d-%d %d:%d:%d.%ld ", theTime->tm_year + COUNT_START, theTime->tm_mon + MONTH_START, theTime->tm_mday, theTime->tm_hour + TIME_ZONE, theTime->tm_min, theTime->tm_sec, NANO_SEC(nanoSec.tv_nsec));

	return _time;
}

/* 

this lines will show the micro sec
BUG could not show this with the -ansi flag
#########################################
#########################################
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"

	sprintf(_time, "%d-%d-%d %d:%d:%d ", theTime->tm_year + COUNT_START, theTime->tm_mon + MONTH_START, theTime->tm_mday, 	theTime->tm_hour + TIME_ZONE, theTime->tm_min, theTime->tm_sec);

#pragma GCC diagnostic pop
*/


