#ifndef __CHARPACKING_H__
#define __CHARPACKING_H__

typedef struct BitChar BitChar;


int pack(char* string);
void BitPrint(char* _str, int _len);
int packStruct(char* _str);
unsigned char BitsAdd(unsigned char _a, unsigned char _b);
void BitPrintChar(unsigned char _num);

#endif /*__CHARPACKING_H__*/
