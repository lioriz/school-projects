#ifndef __MEMORYPAGE_H__
#define __MEMORYPAGE_H__

#include "MemoryManager.h"

class MemPage: public MemManager
{
    public:

        virtual ~MemPage();
        MemPage();
        MemPage(size_t _capacity);
        
        virtual size_t Read(void* _data, size_t _size);
        virtual size_t Read(void* _data, size_t _position, size_t _size);
        virtual size_t Write(const void* _data, size_t _size);
        virtual size_t Write(const void* _data, size_t _position, size_t _size);

        static size_t GetCapacity() {return m_capacity;}
        inline static size_t SetCapacity(size_t _capacity);



    private:

        char* m_data;
        static size_t m_capacity;
};

/****************
SetCapacity
*****************/
inline size_t MemPage::SetCapacity(size_t _capacity)
{
    size_t oldCapacity = m_capacity;

    m_capacity = _capacity;

    return oldCapacity;
}


#endif /*__MEMORYPAGE_H__*/