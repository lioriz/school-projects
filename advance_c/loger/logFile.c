#include "logFile.h"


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
    
    
    if(g_logger.m_logFile == NULL)
    {
    	return 0;
    }

    return fclose(g_logger.m_logFile);
}

/*****************
File_write
*****************/
int File_write(char* _line)
{
	int size; 
    
    size = fprintf(g_logger.m_logFile, "%s", _line);
	
	fflush(g_logger.m_logFile);
	return size;
}
