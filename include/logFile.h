#ifndef __LOG_FILE_H__
#define __LOG_FILE_H__

typedef enum
{
	FILE_SUCCESS,
	FILE_UNINITIALIZE
} File_Stat;


FILE* File_Open(char* _file);
void* File_Close(FILE* _file);
File_Stat File_write(FILE* _file, char* _line);


#endif /*__LOG_FILE_H__*/
