#include <stdlib.h>

#include "SubDataManager.h"

struct SubDM
{
    size_t      m_magic;
};

SubDM* SubDM_Create(void);


void SubDM_Destroy(SubDM* _subDM, void(_cdrDestroyFunc)(void* _cdr));


int SubDM_Upsert(SubDM* _subDM, void* _cdr)
{
    return 0;
}


int SubDM_GetCDR(SubDM* _subDM, void* _searchKey, void** _cdr);


int SubDM_ExtractCDR(SubDM* _subDM, void* _searchKey, void** _cdr);

