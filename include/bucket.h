#ifndef __BUCKET_H__
#define __BUCKET_H__

#include "list.h"
#include "list_itr.h"
#include "list_functions.h"

typedef enum Bucket_Result {
	BUCKET_SUCCESS = 0,
	BUCKET_UNINITIALIZED_ERROR,			
	BUCKET_ALLOCATION_ERROR,				
	BUCKET_NULL_ELEMENT_ERROR,			
	BUCKET_UNDERFLOW_ERROR,
	BUCKET_FAIL				
	
} Bucket_Result;

typedef void (*keyDestroy)(void* key);
typedef void (*valDestroy)(void* value);

typedef int (*BucketActionFunction)(void* _element, void* _context);

typedef struct Bucket Bucket;
typedef struct BucketItr* BucketItr;


Bucket* Bucket_Create(void);

void Bucket_Destroy(Bucket** _pBucket, keyDestroy _key, valDestroy _value);

Map_Result KeyValInsert(Bucket** _bucket, size_t* _nOfBuckets, size_t* _nOfItems, EqualityFunction _keysEqualFunc, void* _key, void* _value)

size_t Bucket_Size(const Bucket* _bucket); 

Bucket_Result Bucket_Push(Bucket* _bucket, void* _item);

Bucket_Result Bucket_Pop(Bucket* _bucket, void** _pItem);

void* BucketItr_Remove(BucketItr _itr);

void* BucketItr_Get(BucketItr _itr);

BucketItr BucketItr_Next(BucketItr _itr);

BucketItr BucketItr_Begin(const Bucket* _bucket);

BucketItr BucketItr_End(const Bucket* _bucket);

int BucketItr_Equals(const BucketItr _a, const BucketItr _b);

BucketItr BucketItr_ForEach(BucketItr _begin, BucketItr _end, BucketActionFunction _action, void* _context);

#endif /*__BUCKET_H__*/








