#ifndef __MEMORYMANAGER_H__
#define __MEMORYMANAGER_H__

#include <stddef.h>

class MemManager
{
    public:

        MemManager();

        virtual size_t Read(void* _data, size_t _size);
        virtual size_t Read(void* _data, size_t _position, size_t _size);
        virtual size_t Write(const void* _data, size_t _size);
        virtual size_t Write(const void* _data, size_t _position, size_t _size);

        size_t GetSize() {return m_size;}
        size_t GetPosition() {return m_position;}
        inline int SetPosition(size_t _position);
        bool IsEmpty() {return m_empty;}
        void SetEmpty(bool _cond) {m_empty = _cond;}
        bool IsFull() {return m_full;}
        void SetFull(bool _cond) {m_full = _cond;}
    
    protected:

        virtual ~MemManager() {}
        inline size_t SetSize(size_t _size);
        

    private:

        size_t m_position;
        bool m_empty;
        bool m_full;
        size_t m_size;
        
        MemManager& operator=(MemManager& _manager);
        MemManager(MemManager& _manager);

};

/*********************
SetPosition
***********************/
inline int MemManager::SetPosition(size_t _position)
{
    if(_position <= m_size)
    {
        m_position = _position;
        
        return 0;
    }

    return -1;
}


/*********************
SetSize
***********************/
inline size_t MemManager::SetSize(size_t _size)
{
    size_t oldSize = m_size;

    m_size = _size;

    return oldSize;
}

#endif /*__MEMORYMANAGER_H__*/