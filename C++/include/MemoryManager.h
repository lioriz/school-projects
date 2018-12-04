#ifndef __MEMORYMANAGER_H__
#define __MEMORYMANAGER_H__


class MemManager
{
    public:

        MemManager();
        MemManager(MemManager& _manager);

        virtual int Read(void* _data, int _size);
        virtual int Read(void* _data, int _position, int _size);
        virtual int Write(void* _data, int _size);
        virtual int Write(void* _data, int _position, int _size);

    protected:

        virtual ~MemManager();
        
        int GetPosition() {return m_position;}
        inline int SetPosition(int _position);
        int GetSize() {return m_size;}
        inline int SetSize(int _size);
        bool IsEmpty() {return m_empty;}
        

    private:

        int m_position;
        bool m_empty;
        int m_size;
        MemManager& operator=(MemManager& _manager);

};

/*********************
SetPosition
***********************/
inline int MemManager::SetPosition(int _position)
{
    int oldPosition = m_position;

    if(_position <= m_size)
    {
        m_position = _position;
        return oldPosition;
    }

    return -1;
}


/*********************
SetSize
***********************/
inline int MemManager::SetSize(int _size)
{
    int oldSize = m_size;

    m_size = _size;

    return oldSize;
}

#endif /*__MEMORYMANAGER_H__*/