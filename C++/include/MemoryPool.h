#ifndef __MEMORYPOOL_H__
#define __MEMORYPOOL_H__

#include <vector>

using namespace std;

#include "MemoryManager.h"
#include "MemoryPage.h"

class MemPool: public MemManager
{
    public:

        virtual ~MemPool();
        MemPool();

        virtual size_t Read(void* _data, size_t _size);
        virtual size_t Read(void* _data, size_t _position, size_t _size);
        virtual size_t Write(const void* _data, size_t _size);
        virtual size_t Write(const void* _data, size_t _position, size_t _size);

    private:

        size_t m_nPages;
        size_t m_currentPage;
        std::vector<MemPage*> m_pageVec;
        std::vector<size_t> m_pageSizeVec;

};

#endif /*__MEMORYPOOL_H__*/