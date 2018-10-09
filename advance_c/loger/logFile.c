#include "logFile.h"
#include <unistd.h>/*getpid*/
#include <pthread.h>/* pthread*/

/*****************
File_Open
*****************/
FILE* File_Open(char* _file)
{
    return fopen(_file, "a");
}
/*****************
File_Close
*****************/
int File_Close(void)
{
    extern Logger* logger_g;
    
    if(logger_g == NULL)
    {
    	return 0;
    }

    return fclose(logger_g->m_logFile);
}

/*****************
File_write
*****************/
int File_write(char* _line)
{
    extern Logger* logger_g;
    
    if(logger_g == NULL)
    {
    	return 0;
    }

    printf("%s", _line);

    return fprintf(logger_g->m_logFile, "%s", _line);
}
