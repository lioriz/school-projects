#ifndef __TRICK_H__
#define __TRICK_H__

typedef struct {
				int* m_table; /*stors the four cards id of the trick*/
				int m_nOfPlays; /*count the numbers of pkayers that played*/
				int m_points; /*count the points of the tick*/
				int m_wasHearts; /*signal if the heart was broken on the deal*/
} Trick;



#endif /*__TRICK_H__*/
