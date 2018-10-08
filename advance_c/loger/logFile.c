#include "logFile.h"

/*****************
File_Open
*****************/
File_Stat File_Open(char* _file);

/*****************
File_Close
*****************/
File_Stat File_Close(char* _file);

/*****************
File_write
*****************/
File_Stat File_write(char* _file, char* _line);
