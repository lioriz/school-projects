#ifndef __MEMORYPAGE_H__
#define __MEMORYPAGE_H__

class MemPage: public MemManager
{
    public:

        ~MemPage();
        MemPage();
        MemPage(int _capacity);
        MemPage(MemPage& _page);
        
        virtual int Read(void* _data, int _size);
        virtual int Read(void* _data, int _position, int _size);
        virtual int Write(void* _data, int _size);
        virtual int Write(void* _data, int _position, int _size);

        int GetCapacity() {return m_capacity;}
        bool IsFull() {return m_full;}



    private:

        void* m_data;
        int m_capacity;
        bool m_full;
};


#endif /*__MEMORYPAGE_H__*/