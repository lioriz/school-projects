#include <stdlib.h>

#include "SubDataObject.h"

struct SubDO
{
    size_t      m_magic;
};

SubDO* SubDO_Create(CallType _type, int _duration, int _download, int _upload, int _partyMSISDN, char* _prtyOperator);


void SubDO_Destroy(SubDO* _subDO);


void* SubDO_Update(void* _oldCDR, void* _newCDR);

