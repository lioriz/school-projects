#ifndef __BUCKET_H__
#define __BUCKET_H__

#include "list.h"
#include "list_itr.h"
#include "list_functions.h"
#include "MapAdtErr.h"

typedef struct Bucket Bucket;
typedef struct BucketItr* BucketItr;

typedef void (*keyDestroy)(void* key);
typedef void (*valDestroy)(void* value);
typedef int (*KeyEqualityFunction)(const void* _firstKey, const void* _secondKey);
typedef int	(*BucketKeyValueActionFunction)(const void* _key, void* _value, void* _context);


Bucket* Bucket_Create(void);

void Bucket_Destroy(Bucket** _pBucket, keyDestroy _key, valDestroy _value);

Map_Result Bucket_Insert(Bucket** _bucket, size_t* _nOfBuckets, size_t* _nOfItems, KeyEqualityFunction _keysEqualFunc, const void* _key, const void* _value);

Map_Result Bucket_Update(Bucket* _bucket, const void* _key, const void* _value, KeyEqualityFunction _keysEqualFunc, void* (*_UpDateFunc)(void* _OldValue, void* _NewValue));

Map_Result Bucket_Remove(Bucket* _bucket, size_t* _nOfBuckets, size_t* _nOfItems, KeyEqualityFunction _keysEqualFunc, const void* _searchKey, void** _pValue);

Map_Result Bucket_Find(const Bucket* _bucket, void** _pValue, KeyEqualityFunction _keysEqualFunc, const void* _key);

size_t Bucket_forEach(Bucket* _bucket, BucketKeyValueActionFunction _action, void* _context);

#endif /*__BUCKET_H__*/








