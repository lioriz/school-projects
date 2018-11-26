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
 * @param[in]       _fileName       -   file name to be open.
 * @param[in]       _place          -   start place in the file, zero in new file. 
 * @param[in]       _messageChanel  -   message chanel with aggregator.
 * @param[in]       _endChanel      -   end message chanel with trigger.
 * @param[in]       _messageId      -   message ID.
 * @param[in]       _semaphoreId    -   semaphores ID.
 * @return          Reader*         -   on success.
 * @retval          NULL            -   on failior. 
 *
 */
Reader* Reader_Create(const char* _fileName, long _place, long _messageChanel, long _endChanel, int _messageId, int _semaphoreId);

/**  
 * @brief Destroy the reader and close the file.   
 * @param[in]       _reader - pointer to reader. 
 * @return          void.
 *
 */
void Reader_Destroy(Reader* _reader);

/**  
 * @brief Read the lines from the file, pars them and send the cdr struct.   
 * @param[in]       _reader - pointer to reader.
 * @return          nunber of line that send.
 * @retval          -1  - on failior. 
 *
 */
int Reader_Read(Reader* _reader);


#endif /*__READER_H__*/