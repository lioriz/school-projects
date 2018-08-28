#ifndef __BIT_H__
#define __BIT_H__

typedef struct BitMap BitMap;
typedef int(* Bit)(BitMap*, unsigned int);
	
int BitOn(BitMap* _bitMap, unsigned int _bn);
int BitOff(BitMap* _bitMap, unsigned int _bn);
int IsBitOn(BitMap* _bitMap, unsigned int _bn);
BitMap* BitMapCreate(unsigned int _nof);
void BitMapDestroy(BitMap* _bitMap);

#endif /*__BIT_H__*/
