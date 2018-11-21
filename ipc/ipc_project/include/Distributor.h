#ifndef __DISTRIBUTOR_H__
#define __DISTRIBUTOR_H__
/** 
 * @brief Receive the cdr massage and distribute it to the data managers. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */        
           
#include "SubDataManager.h"
#include "OpDataManager.h"
#include "Message.h"



typedef struct Distributor Distributor;

/**  
 * @brief Create the despatcher.   
 * @param[in]       _message - Pionter to message.   
 * @return          Despatcher* - on success.
 * @retval          NULL - on failior. 
 *
 */
Distributor* Distributor_Create(Message* _message, long _chanel, SubDM* _subDM, OpDM* _opDM);

/**  
 * @brief Destroy the despatcher.   
 * @param[in]       _despatcher - pointer to despatcher. 
 * @return          void.
 *
 */
void Distributor_Destroy(Distributor* _distributor);

/**  
 * @brief Wait cdr message and distribute the element to the data managers.   
 * @param[in]       _despatcher - pointer to despatcher.
 * @return          0 - on success.
 * @retval          -1 - on failior.
 *
 */
int Distributor_Distribute(Distributor* _distributor, void* _cdr);


#endif /*__DISTRIBUTOR_H__*/