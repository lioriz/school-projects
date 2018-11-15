#include <stdlib.h>
#include "list.h"
#include "list_itr.h"
#include "list_functions.h"
#include "bucket.h"

#define MAGIC 0xdeedbeef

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
    void* m_item;
}Pair;

#define IS_INVALID(B) ((B) == NULL || (B)->m_magic != MAGIC)

/*********************
Pair_Key_Val_Destroy NS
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
		destroyFuncs->m_valDestroy(((Pair*)_pair)->m_item);
	}
	
	free(_pair);
	
	return 1;
}

/*********************
PairItrFind
**********************/
BucketItr PairItrFind(Bucket* _bucket, EqualityFunction _keysEqualFunc, void* _key)
{
	size_t i;
	BucketItr itr;
	Pair* item;
	
	itr = BucketItr_Begin( _bucket);
	
	for(i = Bucket_Size(_bucket) ; i > 0 ; --i)
	{
		item = (Pair*)BucketItr_Get(itr);
		
		if(_keysEqualFunc(item->m_key, _key))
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
	pair->m_item = _value;
	
	return pair;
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
KeyValInsert
**********************/
Map_Result KeyValInsert(Bucket** _bucket, size_t* _nOfBuckets, size_t* _nOfItems, EqualityFunction _keysEqualFunc, void* _key, void* _value)
{
	Pair* pair;

	pair = PairCreate(_key, _value);
	
	if(pair == NULL)
	{
		return MAP_ALLOCATION_ERROR;
	}

	if(*_bucket == NULL)
	{
		*_bucket = Bucket_Create();
		if(*_bucket == NULL)
		{
			free(pair);
			return MAP_ALLOCATION_ERROR;	
		}
	}
	else if(PairItrFind(*_bucket, _keysEqualFunc, pair->m_key))
	{
		free(pair);
		return MAP_KEY_DUPLICATE_ERROR;
	}
	
	if(!Bucket_Size(*_bucket))
	{
		++*_nOfBuckets;
	}
	
	Bucket_Push(*_bucket, pair);
	++*_nOfItems;
	
	return MAP_SUCCESS;
}

/*********************
RemovePair
**********************/
Map_Result RemovePair(Bucket* _bucket, size_t* _nOfBuckets, size_t* _nOfItems, EqualityFunction _keysEqualFunc, void* _searchKey, void** _pValue)
{
	Pair* pair;
	BucketItr itr;
	
	if(NULL == _bucket)
	{
		return MAP_UNINITIALIZED_ERROR;
	}

	itr = PairItrFind(_bucket, _keysEqualFunc, _searchKey);

	if(!itr)
	{
		return MAP_KEY_NOT_FOUND_ERROR;
	}

	pair = BucketItr_Remove(itr);

	*_pValue = pair->m_item;

	if(Bucket_Size(_bucket) == 0)
	{
		--*_nOfBuckets;
	}

	--*_nOfItems;

	free(pair);

	return MAP_SUCCESS;
}






/*****************
Bucket_Size
*****************/
size_t Bucket_Size(const Bucket* _bucket)
{
    if(IS_INVALID(_bucket))
    {
        return 0;
    }

    return List_Size(_bucket->m_list);
} 

/*****************
Bucket_Push
*****************/
Bucket_Result Bucket_Push(Bucket* _bucket, void* _item)
{
    List_Result status;
    
    if(IS_INVALID(_bucket))
    {
        return BUCKET_UNINITIALIZED_ERROR;
    }

    status = List_PushHead(_bucket->m_list, _item);

    return (status == LIST_SUCCESS) ? BUCKET_SUCCESS :
           (status == LIST_UNINITIALIZED_ERROR) ? BUCKET_UNINITIALIZED_ERROR :
           (status == LIST_NULL_ELEMENT_ERROR) ? BUCKET_NULL_ELEMENT_ERROR :
           (status == LIST_ALLOCATION_ERROR) ? BUCKET_ALLOCATION_ERROR : BUCKET_FAIL;
}

/*****************
Bucket_Pop
*****************/
Bucket_Result Bucket_Pop(Bucket* _bucket, void** _pItem)
{
    List_Result status;

    if(IS_INVALID(_bucket) || NULL == _pItem)
    {
        return BUCKET_UNINITIALIZED_ERROR;
    }
    
    status = List_PopTail(_bucket->m_list, _pItem);

    return (status == LIST_SUCCESS) ? BUCKET_SUCCESS :
           (status == LIST_UNINITIALIZED_ERROR) ? BUCKET_UNINITIALIZED_ERROR :
           (status == LIST_UNDERFLOW_ERROR) ? BUCKET_UNDERFLOW_ERROR : BUCKET_FAIL;
}

/*****************
BucketItr_Remove
*****************/
void* BucketItr_Remove(BucketItr _itr)
{
    return ListItr_Remove((ListItr)_itr);
}

/*****************
BucketItr_Get
*****************/
void* BucketItr_Get(BucketItr _itr)
{
    return ListItr_Get((ListItr)_itr);
}

/*****************
BickerItr_Next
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


