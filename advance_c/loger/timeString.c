#include <time.h>
#include <stdio.h>

#include "timeString.h"

#define MAXWORD 100
#define COUNT_START 1900
#define MONTH_START 1
#define NANO_SEC(NANO) (NANO) / 100000 
#define TIME_ZONE 3

char* GetTime(char* _time)
{
	struct tm* TheTime;
	struct timespec NanoSec;
	time_t rawtime;
	
  	time(&rawtime);

  	TheTime = gmtime(&rawtime);
	clock_gettime(CLOCK_REALTIME, &NanoSec);
	
	sprintf(_time, "%d-%d-%d %d:%d:%d.%ld ", TheTime->tm_year + COUNT_START, TheTime->tm_mon + MONTH_START, TheTime->tm_mday, TheTime->tm_hour + TIME_ZONE, TheTime->tm_min, TheTime->tm_sec, NANO_SEC(NanoSec.tv_nsec));
	
	return _time;
}
