#ifndef __TEIGGER_H__
#define __TEIGGER_H__
/** 
 * @brief Create reader proccess for every file. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */

#include "Message.h"

typedef struct Trigger Trigger;

/**  
 * @brief Create the trigger, and open the config file.   
 * @param[in]       _config         - The config file to be open.
 * @param[in]       _messageChanel  - Message chanel betwin reader and aggregator. 
 * @param[in]       _endChanel      - Message chanel betwin trigger and reader.
 * @param[in]       _messageId      - Message id.
 * @param[in]       _semaphoreId    - Semaphore id.
 * @return          Trigger* - on success.
 * @retval          NULL on allocation failior or file nor exist. 
 *
 */
Trigger* Trigger_Create(const char* _config, long _messageChanel, long _endChanel, int _messageId, int _semaphoreId);

/**  
 * @brief Destroy the trigger, and close the config file.   
 * @param[in]       _trigger        - pointer to trigger. 
 * @return          void.
 *
 */
void Trigger_Destroy(Trigger* _trigger);

/**  
 * @brief Run the trigger in the shared folder and start to read the file.   
 * @param[in]       _trigger        - pointer to trigger. 
 * @return          0               - on success.
 * @retval          -1              - on failior. 
 *
 */
int Trigger_Run(const Trigger* _trigger);

/**  
 * @brief Pause the trigger from reading the file and pause the readers.   
 * @param[in]       _trigger        - pointer to trigger. 
 * @return          0               - on success.
 * @retval          -1              - on failior. 
 *
 */
int Trigger_Pause(Trigger* _trigger);

/**  
 * @brief Stop the trigger from reading the file and stop the readers.   
 * @param[in]       _trigger        - pointer to trigger. 
 * @return          0               - on success.
 * @retval          -1              - on failior. 
 *
 */
int Trigger_Stop(Trigger* _trigger);


#endif /*__TEIGGER_H__*/