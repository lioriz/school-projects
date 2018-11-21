#include <stdlib.h> 

#include "SubContainer.h"

struct SubContainer
{
    size_t      m_magic;
};

SubContainer* SubContainer_Create(size_t _capacity);


int SubContainer_Upsert(SubContainer* _subContainer, const void* _key, const void* _subDS);

int SubContainer_Get(SubContainer* _subContainer, const void* _key, const void** _subDS);


int SubContainer_Extract(SubContainer* _subContainer, const void* _key, const void** _subDS);





