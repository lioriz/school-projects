#ifndef __READER_H__
#define __READER_H__
/** 
 * @brief Read from the file and divide it in to CDR lines. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 

typedef Reader Reader;

/**  
 * @brief Create the reader and open the file.   
 * @param[in]       _fileName - file name to be open. 
 * @param[in]       _message - Pionter to message.
 * @return          Reader* - on success.
 * @retval          NULL - on failior. 
 *
 */
Reader* Reader_Create(char* _fileName, Message* _message);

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

/**  
 * @brief Pause the reader.   
 * @param[in]       _reader - pointer to reader. 
 * @return          0 - on success.
 * @retval          -1 - on failior. 
 *
 */
int Reader_Pause(Reader* _reader);


#endif /*__READER_H__*/