
#include "MemoryManager.h"
#include "MemoryPool.h"

/******************
Default destractor
*******************/
MemPool::~MemPool()
{

}

/******************
Default costractor
*******************/
MemPool::MemPool()
{
    MemPage* page = new MemPage;

    std::vector<MemPage*>::iterator it1;
    std::vector<size_t>::iterator it2;
    
    it1 = m_pageVec.begin();
    it2 = m_pageSizeVec.begin();

    m_nPages = 1;
    m_currentPage = 1;

    m_pageVec.insert(it1, NULL);
    m_pageSizeVec.insert(it2, 0);

    it1 = m_pageVec.end();
    it2 = m_pageSizeVec.end();


    m_pageVec.insert(it1, page);
    m_pageSizeVec.insert(it2, 0);
}


/******************
Read
*******************/
size_t MemPool::Read(void* _data, size_t _dataSize)
{
    size_t readAmount = 0, totalRead = 0;

    if(GetSize() == GetPosition())
    {
        return 0;
    }

    while(readAmount < _dataSize)
    {
        _dataSize -= readAmount;
        totalRead += readAmount;

        readAmount = m_pageVec[m_currentPage]->Read((char*)_data + totalRead, GetPosition() - m_pageSizeVec[m_currentPage - 1], _dataSize);
        SetPosition(GetPosition() + readAmount);
        
        if(readAmount == 0)
        {
            break;
        }

        if(readAmount < _dataSize)
        {
            ++m_currentPage;
        }
    }
    
    return totalRead;
}

/******************
Read from
*******************/
size_t MemPool::Read(void* _data, size_t _position, size_t _dataSize)
{
    size_t readAmount = 0, totalRead = 0;

    if(GetSize() <= _position)
    {
        return 0;
    }

    SetPosition(_position);

    for(size_t i = 0 ; i <= m_nPages ; ++i)
    {
        if(_position < m_pageSizeVec[i])
        {
            m_currentPage = i;
            break;
        }
    }

    while(readAmount < _dataSize)
    {
        _dataSize -= readAmount;
        totalRead += readAmount;

        readAmount = m_pageVec[m_currentPage]->Read((char*)_data + totalRead, GetPosition() - m_pageSizeVec[m_currentPage - 1], _dataSize);
        SetPosition(GetPosition() + readAmount);
        
        if(readAmount == 0)
        {
            break;
        }

        if(readAmount < _dataSize)
        {
            ++m_currentPage;
        }
    }
    
    return totalRead;
}

/******************
Write
*******************/
size_t MemPool::Write(const void* _data, size_t _dataSize)
{
    size_t writeAmount = 0, totalWrite = 0;
    std::vector<MemPage*>::iterator it1;
    std::vector<size_t>::iterator it2;

    while(writeAmount < _dataSize)
    {
        writeAmount = m_pageVec[m_currentPage]->Write((char*)_data + totalWrite, GetPosition() - m_pageSizeVec[m_currentPage - 1], _dataSize);

        
        _dataSize -= writeAmount;
        totalWrite += writeAmount;

        if(GetSize() < (GetPosition() + writeAmount))
        {
            SetSize(GetPosition() + writeAmount);
        }

        SetPosition(GetPosition() + writeAmount);

        if(m_pageSizeVec[m_currentPage] < (m_pageSizeVec[m_currentPage - 1] + writeAmount))
        {
            m_pageSizeVec[m_currentPage] = (m_pageSizeVec[m_currentPage - 1] + writeAmount);
        }

        if(m_pageVec[m_currentPage]->IsFull())
        {
            if(m_currentPage == m_nPages)
            {
                MemPage* page = new MemPage;

                it1 = m_pageVec.end();
                m_pageVec.insert(it1, page);

                it2 = m_pageSizeVec.end();
                m_pageSizeVec.insert(it2, GetSize());

                ++m_nPages;
                ++m_currentPage;
            }
            else
            {
                ++m_nPages;
            }
        }

        if(!writeAmount)
        {
            break;
        }

    }
    
    return totalWrite;
}

/******************
Write from
*******************/
size_t MemPool::Write(const void* _data, size_t _position, size_t _dataSize)
{
    size_t writeAmount = 0, totalWrite = 0;
    std::vector<MemPage*>::iterator it1;
    std::vector<size_t>::iterator it2;

    if(GetSize() < _position)
    {
        return 0;
    }

    SetPosition(_position);

    for(size_t i = 0 ; i <= m_nPages ; ++i)
    {
        if(_position < m_pageSizeVec[i])
        {
            m_currentPage = i;
            break;
        }
    }

    while(writeAmount < _dataSize)
    {
        writeAmount = m_pageVec[m_currentPage]->Write((char*)_data + totalWrite, GetPosition() - m_pageSizeVec[m_currentPage - 1], _dataSize);
        
        _dataSize -= writeAmount;
        totalWrite += writeAmount;

        if(GetSize() < (GetPosition() + writeAmount))
        {
            SetSize(GetPosition() + writeAmount);
        }

        SetPosition(GetPosition() + writeAmount);

        if(m_pageSizeVec[m_currentPage] < (m_pageSizeVec[m_currentPage - 1] + writeAmount))
        {
            m_pageSizeVec[m_currentPage] = (m_pageSizeVec[m_currentPage - 1] + writeAmount);
        }

        if(m_pageVec[m_currentPage]->IsFull())
        {
            if(m_currentPage == m_nPages)
            {
                MemPage* page = new MemPage;

                it1 = m_pageVec.end();
                m_pageVec.insert(it1, page);

                it2 = m_pageSizeVec.end();
                m_pageSizeVec.insert(it2, GetSize());

                ++m_nPages;
                ++m_currentPage;
            }
            else
            {
                ++m_nPages;
            }
        }
    }
    
    return totalWrite;
}

