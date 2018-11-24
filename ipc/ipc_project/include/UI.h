#ifndef __UI_H__
#define __UI_H__
/** 
 * @brief User interface. 
 * @author Lior Izrael (lioriz888@gmail.com)
 * @see 
 * @bugs
 */ 

typedef strucrt UI UI;

UI* UI_Create(int _semid, long _chanel);

void UI_Destroy(UI* _ui);

int UIRun(UI* _ui);




#endif /*__UI_H__*/