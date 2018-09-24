/*
 * gdb_com.h
 * macro commands for the gdb
 *			desined for project heartd
 * Version: 1.0
 *      Author: Lior Izrael
 * 	    Lioriz888@gmail.com
 */

#ifndef __GDB_COM_H__
#define __GDB_COM_H__


/*Display players hand*/

#define PRINT_HAND(GAME){	\
		int i, j;	\
		\
		for(i = 0 ; i < SUI_NUM ; ++i)	\
		{	\
			display *GAME->m_players[i]->m_name;	\
			for(j = 0 ; j < SUI_NUM ; ++j)	\
			{	\
				display *GAME->m_players[i]->m_hand[3]->m_items @ 13;	\
			}	\
		}	\
	}
	
#define PRINT_TRICK(TRICK){	\
		display *TRICK->m_table->m_items @ 4;	\
		display TRICK->m_wasHeart;	\
	}



#endif /* __GDB_COM_H__ */

