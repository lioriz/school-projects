#ifndef __READER_H__
#define __READER_H__
/** 
 * @brief Read from the file and divide it in to CDR lines. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 

#include "Message.h"

typedef struct Reader Reader;

typedef enum
{
    SEM_READER_COUNT,
    SEM_READER_LOCK,
    SEM_NUM
}SemType;

/**  
 * @brief Create the reader and open the file.   
 * @param[in]       _fileName - file name to be open. 
 * @param[in]       _message - Pionter to message.
 * @return          Reader* - on success.
 * @retval          NULL - on failior. 
 *
 */
Reader* Reader_Create(char* _fileName, Message* _message, long _chanel, int* _readerSem);

/**  
 * @brief Destroy the reader and close the file.   
 * @param[in]       _reader - pointer to reader. 
 * @return          void.
 *
 */
void Reader_Destroy(Reader* _reader);

/**  
 * @brief Create the reader and open the file.   
 * @param[in]       _reader - pointer to reader.
 * @param[in/out]   _line - output string.
 * @return          number of charecters in line.
 * @retval          -1 - on failior. 
 *
 */
int Reader_Read(Reader* _reader, char* _line);


#endif /*__READER_H__*/