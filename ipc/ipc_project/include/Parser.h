#ifndef __PARSER_H__
#define __PARSER_H__
/** 
 * @brief Break the line into CDR elements and build CDR struct. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 

#include "CDR.h"

/**  
 * @brief Break the line in to cdr struct.   
 * @param[in]       _cdrLine - cdr line. 
 * @return          Pointer to cdr - on success.
 * @retval          NULL - on failior. 
 *
 */
void* Parser_BreakLine(const char* _cdrLine);


#endif /*__PARSER_H__*/