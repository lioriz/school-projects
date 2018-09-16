#ifndef __TRICK_H__
#define __TRICK_H__

#include "Vector.h"

typedef struct {
				Vector* m_table; /*stors the four cards id of the trick*/
				int m_points; /*count the points of the tick*/
				int m_wasHearts; /*signal if the heart was broken on the deal*/
} Trick;



#endif /*__TRICK_H__*/
