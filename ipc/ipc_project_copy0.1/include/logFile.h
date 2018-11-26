#ifndef __LOG_FILE_H__
#define __LOG_FILE_H__

#include <stdio.h> /*FILE*/
#include "logger_ver.h"



typedef enum
{
	FILE_SUCCESS,
	FILE_UNINITIALIZE
} File_Stat;

/**  
 * @brief open the log file 
 * @param[in] 		_file - file name and addres
 * @return 			pointer to file		
 *
 */
FILE* File_Open(char* _file);
/**  
 * @brief close the file
 * @param[in] 		void
 * @return 			the return value of fclose		
 *
 */
int File_Close(void);
/**  
 * @brief write to the file  
 * @param[in] 		_line - the line to print to the file
 * @return 			the return value of fprintf		
 *
 */
int File_write(char* _line);


#endif /*__LOG_FILE_H__*/
