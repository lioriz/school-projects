#ifndef __VECTORS_H__
#define __VECTORS_H__
#include <stddef.h>/*for size_t*/
#include "ADTDefs.h"/*for the enom*/
#include <stdio.h>/*for the in/out function*/
#include <stdlib.h>/*for the allocation function*/

typedef struct Vector Vector;

Vector* VectorCreate(size_t _initialSize, size_t _extensionBblockSize);
void    VectorDestroy(Vector* _vector);
 
ADTErr  VectorAdd(Vector *_vector,  int  _item); /* Add item to end. */
ADTErr  VectorDelete(Vector *_vector,  int* _item); /* Remove from end. */

ADTErr  VectorGet(const Vector *_vector, size_t _index, int *_item);
ADTErr  VectorSet(Vector *_vector, size_t _index, int  _item);
ADTErr  VectorItemsNum(const Vector *_vector, size_t* _numOfItems);

/*  Unit-Test functions  */
void    VectorPrint(const Vector *_vector);
void   	SmallPrint(const Vector *_vector);
int 	CheckVector(Vector* _vector, int* _ref);
void 	VectorFill(Vector* _vector, int max);
#endif /*__VECTORS_H__*/
