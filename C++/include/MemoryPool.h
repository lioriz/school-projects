#ifndef __MEMORYPOOL_H__
#define __MEMORYPOOL_H__

class MemPool: MemManager
{
    public:

        MemPool();
        MemPool(int _capacity);
        MemPool(MemPool& _pool);

        virtual int Read(void* _data, int _size);
        virtual int Read(void* _data, int _position, int _size);
        virtual int Write(void* _data, int _size);
        virtual int Write(void* _data, int _position, int _size);

    private:

        int m_nPages;
        vector m_vec;

};

#endif /*__MEMORYPOOL_H__*/