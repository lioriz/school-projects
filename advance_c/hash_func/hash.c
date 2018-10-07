
# include <sdtio.h>
# include <sdtlib.h>

# include "HashMap.h"
#include "list.h"
#include "list_itr.h"

#define MAGIC 0xdeadbeaf
#define UNMAGIC 0xfeadbeaf

#define IS_INVALID(H) ((H) == NULL || (H)->m_magic != MAGIC)

struct Pair 
{
    void* m_key
}

struct HashMap
{
    size_t          m_magic;    
    List**          m_buckets;      /**< Array of buckets list*/
    size_t          m_size;         /**< Array size*/
    size_t          m_nOfBuckets;   /**< Num of non empty baskets*/
    size_t          m_nOfItems;     /**< Num of items in the set*/  
	HashFunction    m_hashFunc;     /**< The hash fanction*/
    EqualityFunction m_keysEqualFunc;/**< The key compare fanction*/
};
/*********************
HashMap_Create
**********************/
HashMap* HashMap_Create(size_t _capacity, HashFunction _hashFunc, EqualityFunction _keysEqualFunc)
{
    HashMap* hash;

    if(_capacity == 0 || _hashFunc == NULL || _keysEqualFunc == NULL)
    {
        return NULL;
    }

    hash = malloc();
}
