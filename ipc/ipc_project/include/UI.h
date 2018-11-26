#ifndef __UI_H__
#define __UI_H__
/** 
 * @brief User interface. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 

typedef struct UI UI;


/**  
 * @brief Create UI.   
 * @param[in]       _msgid          - message id to communicate with the query manager.
 * @param[in]       _queryChanel    - chanel to receive message from the query manager.
 * @param[in]       _myChanel       - chanel to send message to the query manager.
 * @return          UI*             - on success.
 * @retval          NULL            - on failior. 
 *
 */
UI* UI_Create(int _msgid, long _queryChanel, long _myChanel);

/**  
 * @brief Create UI.   
 * @param[in]       _ui             - pointer to UI.
 * @return          void
 *
 */
void UI_Destroy(UI* _ui);

/**  
 * @brief Run UI.   
 * @param[in]       _ui             - pointer to UI.
 * @return          0               - on success.
 * @retval          -1              - on failior. 
 *
 */
int UI_Run(UI* _ui);

#endif /*__UI_H__*/