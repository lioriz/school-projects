#include <stdlib.h>

#include "list.h"
#include "list_itr.h"
#include "list_functions.h"
#include "bucket.h"

#define IS_INVALID(B) ((B) == NULL || (B)->m_magic != MAGIC)
#define MAGIC 0xdeedbeef

typedef int (*BucketActionFunction)(void* _element, void* _context);

struct Bucket
{
    size_t  m_magic;
    List*   m_list;
};

typedef struct  
{
    keyDestroy m_keyDestroy;
    valDestroy m_valDestroy;
}KeyValDestroy;

typedef struct  
{
    void* m_key;
    void* m_value;
}Pair;


/*****************
BucketItr_Get
*****************/
void* BucketItr_Get(BucketItr _itr)
{
    return ListItr_Get((ListItr)_itr);
}

/*****************
BucketItr_Set
*****************/
void* BucketItr_set(BucketItr _itr, void* _element)
{
    return ListItr_Set((ListItr)_itr, _element);
}

/*****************
BucketItr_Remove
*****************/
void* BucketItr_Remove(BucketItr _itr)
{
    return ListItr_Remove((ListItr)_itr);
}

/*****************
BucketItr_Next
*****************/
BucketItr BucketItr_Next(BucketItr _itr)
{
    return (BucketItr)ListItr_Next((ListItr)_itr);
}

/*****************
BucketItr_Begin
*****************/
BucketItr BucketItr_Begin(const Bucket* _bucket)
{
    return (BucketItr)ListItr_Begin(_bucket->m_list);
}

/*****************
BucketItr_End
*****************/
BucketItr BucketItr_End(const Bucket* _bucket)
{
    return (BucketItr)ListItr_End(_bucket->m_list);
}

/*****************
BucketItr_Equals
*****************/
int BucketItr_Equals(const BucketItr _a, const BucketItr _b)
{
    return ListItr_Equals((const ListItr)_a, (const ListItr)_b);
}

/*****************
BucketItr_ForEach
*****************/
BucketItr BucketItr_ForEach(BucketItr _begin, BucketItr _end, BucketActionFunction _action, void* _context)
{
    return (BucketItr)ListItr_ForEach((ListItr)_begin, (ListItr)_end, _action, _context);
}

/*****************
BucketSize
*****************/
size_t BucketSize(const Bucket* _bucket)
{
    if(IS_INVALID(_bucket))
    {
        return 0;
    }

    return List_Size(_bucket->m_list);
} 

/*********************
Pair_Key_Val_Destroy 
**********************/
static int Bucket_Key_Val_Destroy(void* _pair, void* _destroyFuncs)
{
	KeyValDestroy* destroyFuncs = (KeyValDestroy*)_destroyFuncs;
	
	if(destroyFuncs->m_keyDestroy)
	{
		destroyFuncs->m_keyDestroy(((Pair*)_pair)->m_key);
	}
	
	if(destroyFuncs->m_valDestroy)
	{
		destroyFuncs->m_valDestroy(((Pair*)_pair)->m_value);
	}
	
	free(_pair);
	
	return 1;
}

/*********************
PairItrFind
**********************/
static BucketItr PairItrFind(const Bucket* _bucket, KeyEqualityFunction _keysEqualFunc,const void* _key)
{
	size_t i;
	BucketItr itr;
	Pair* pair;
	
	itr = BucketItr_Begin( _bucket);
	
	for(i = BucketSize(_bucket) ; i > 0 ; --i)
	{
		pair = (Pair*)BucketItr_Get(itr);
		
		if(_keysEqualFunc(pair->m_key, _key))
		{
			return itr;
		}
		      
		itr = BucketItr_Next(itr);
	}
	
	return NULL;
}

/*********************
PairCreate
**********************/
static Pair* PairCreate(void* _key, void* _value)
{	
	Pair* pair;
	
	pair = (Pair*)malloc(sizeof(Pair));
	if(pair == NULL)
	{
		return NULL;
	}
	
	pair->m_key = _key;
	pair->m_value = _value;
	
	return pair;
}	


/*****************
Bucket_Push
*****************/
Map_Result Bucket_Push(Bucket* _bucket, void* _item)
{
    List_Result status;
    
    if(IS_INVALID(_bucket))
    {
        return MAP_UNINITIALIZED_ERROR;
    }

    status = List_PushHead(_bucket->m_list, _item);

    return (status == LIST_SUCCESS) ? MAP_SUCCESS :
           (status == LIST_UNINITIALIZED_ERROR) ? MAP_UNINITIALIZED_ERROR :
           (status == LIST_ALLOCATION_ERROR) ? MAP_ALLOCATION_ERROR : MAP_FAIL;
}

/*****************
Bucket_Pop
*****************/
Map_Result Bucket_Pop(Bucket* _bucket, void** _pItem)
{
    List_Result status;

    if(IS_INVALID(_bucket) || NULL == _pItem)
    {
        return MAP_UNINITIALIZED_ERROR;
    }
    
    status = List_PopTail(_bucket->m_list, _pItem);

    return (status == LIST_SUCCESS) ? MAP_SUCCESS :
           (status == LIST_UNINITIALIZED_ERROR) ? MAP_UNINITIALIZED_ERROR : MAP_FAIL;
}

/********************************************************************/

/*****************
Bucket_Create
*****************/
Bucket* Bucket_Create(void)
{
    Bucket* bucket;

    bucket = (Bucket*)malloc(sizeof(Bucket));
    
    if(NULL == bucket)
    {
        return NULL;    
    }

    bucket->m_list = List_Create();

    if(NULL == bucket->m_list)
    {
        free(bucket);
        return NULL;    
    }

    bucket->m_magic = MAGIC;

    return bucket;   
}


/*****************
Bucket_Destroy
*****************/
void Bucket_Destroy(Bucket** _pBucket, keyDestroy _key, valDestroy _value)
{
    KeyValDestroy destroyFuncs;
	BucketItr begin, end;

    if(!IS_INVALID(*_pBucket) || _pBucket)
    {
        destroyFuncs.m_keyDestroy = _key;
		destroyFuncs.m_valDestroy = _value;

        begin = BucketItr_Begin(*_pBucket);
        end = BucketItr_End(*_pBucket);
        
        BucketItr_ForEach(begin, end, Bucket_Key_Val_Destroy, &destroyFuncs);

        List_Destroy(&((*_pBucket)->m_list), NULL);

        ((*_pBucket)->m_magic = 0);

        free(*_pBucket);

        *_pBucket = NULL;
    }
}


/*********************
Bucket_Insert
**********************/
Map_Result Bucket_Insert(Bucket** _bucket, size_t* _nOfBuckets, size_t* _nOfItems, KeyEqualityFunction _keysEqualFunc, const void* _key, const void* _value)
{
	Pair* pair;

	if(IS_INVALID(*_bucket))
	{
		*_bucket = Bucket_Create();

		if(*_bucket == NULL)
		{
			return MAP_ALLOCATION_ERROR;	
		}
	}
	else if(PairItrFind(*_bucket, _keysEqualFunc, _key))
	{
		return MAP_KEY_DUPLICATE_ERROR;
	}

	pair = PairCreate((void*)_key, (void*)_value);
	
	if(pair == NULL)
	{
		return MAP_ALLOCATION_ERROR;
	}
	
	if(BucketSize(*_bucket) == 0)
	{
		++*_nOfBuckets;
	}
	
	Bucket_Push(*_bucket, pair);
	++*_nOfItems;
	
	return MAP_SUCCESS;
}

/*********************
Bucket_Update
**********************/
Map_Result Bucket_Update(Bucket* _bucket, const void* _key, const void* _value, KeyEqualityFunction _keysEqualFunc, void* (*_UpDateFunc)(void* _oldValue, void* _newValue))
{
	Pair* pair;
	BucketItr itr;
	
	if(IS_INVALID(_bucket))
	{
		return MAP_UNINITIALIZED_ERROR;
	}

	itr = PairItrFind(_bucket, _keysEqualFunc, _key);

	if(NULL == itr)
	{
		return MAP_KEY_NOT_FOUND_ERROR;
	}

	pair = (Pair*)BucketItr_Get(itr);

	pair->m_value = _UpDateFunc(pair->m_value, (void*)_value);

	BucketItr_set(itr, pair);

	return MAP_SUCCESS;
}

/*********************
Bucket_Remove
**********************/
Map_Result Bucket_Remove(Bucket* _bucket, size_t* _nOfBuckets, size_t* _nOfItems, KeyEqualityFunction _keysEqualFunc, const void* _searchKey, void** _pValue)
{
	Pair* pair;
	BucketItr itr;
	
	if(IS_INVALID(_bucket))
	{
		return MAP_UNINITIALIZED_ERROR;
	}

	itr = PairItrFind(_bucket, _keysEqualFunc, _searchKey);

	if(NULL == itr)
	{
		return MAP_KEY_NOT_FOUND_ERROR;
	}

	pair = BucketItr_Remove(itr);

	*_pValue = pair->m_value;

	if(BucketSize(_bucket) == 0)
	{
		--*_nOfBuckets;
	}

	--*_nOfItems;

	free(pair);

	return MAP_SUCCESS;
}


/*****************
Bucket_Find
*****************/
Map_Result Bucket_Find(const Bucket* _bucket, void** _pValue, KeyEqualityFunction _keysEqualFunc, const void* _key)
{
	Pair* pair;
	BucketItr itr;
	
	if(IS_INVALID(_bucket))
	{
		return MAP_UNINITIALIZED_ERROR;
	}

	itr = PairItrFind(_bucket, _keysEqualFunc, _key);

	if(NULL == itr)
	{
		return MAP_KEY_NOT_FOUND_ERROR; 
	}
		
	pair = BucketItr_Get(itr);
	*_pValue = pair->m_value;
	
	return MAP_SUCCESS;
}




/*****************
Bucket_forEach
*****************/
size_t Bucket_forEach(Bucket* _bucket, BucketKeyValueActionFunction _action, void* _context)
{
	size_t count = 0; 
	BucketItr begin, end;
	Pair* pair;

	if(IS_INVALID(_bucket))
	{
		return MAP_UNINITIALIZED_ERROR;
	}

	begin = BucketItr_Begin(_bucket);
	end = BucketItr_End(_bucket);

	for(; !BucketItr_Equals(begin , end) ; begin = BucketItr_Next(begin))
	{
		++count;
		pair = (Pair*)BucketItr_Get(begin);
		if(!_action((const void*)(pair->m_key), pair->m_value, _context))
		{
			return count;
		}
	}
	
	return count;
}

