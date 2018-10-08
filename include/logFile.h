#ifndef __LOG_FILE_H__
#define __LOG_FILE_H__

typedef enum
{
	FILE_SUCCESS,
	FILE_UNINITIALIZE
} File_Stat;


File_Stat File_Open(char* _file);
File_Stat File_Close(char* _file);
File_Stat File_write(char* _file, char* _line);


#endif /*__LOG_FILE_H__*/
