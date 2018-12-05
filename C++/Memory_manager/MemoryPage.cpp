#include <string.h>


#include "MemoryPage.h"

#define DEFAULT_CAPACITY 2

size_t MemPage::m_capacity = DEFAULT_CAPACITY;

/*******************
Default destractor
*******************/
MemPage::~MemPage()
{
    delete [] m_data;
}

/*******************
Default constractor
*******************/
MemPage::MemPage()
{
    m_data = new char[m_capacity];
}

/*******************
Constractor capacity
*******************/
MemPage::MemPage(size_t _capacity)
{
    m_capacity = _capacity;
    m_data = new char[m_capacity];
}

/*******************
Read
*******************/
size_t MemPage::Read(void* _data, size_t _dataSize)
{
    size_t difference;

    if(GetSize() == GetPosition())
    {
        return 0;
    }

    difference = GetSize() - GetPosition();

    if(difference > _dataSize)
    {
        memcpy(_data, m_data + GetPosition(), _dataSize);

        SetPosition(GetPosition() + _dataSize);

        return _dataSize;
    } 

    memcpy(_data, m_data + GetPosition(), difference);

    SetPosition(GetSize());

    return difference;
}

/*******************
Read from position
*******************/
size_t MemPage::Read(void* _data, size_t _position, size_t _dataSize)
{
    size_t difference;

    if(GetSize() <= _position)
    {
        return 0;
    }

    difference = GetSize() - _position;
    
    if(difference >= _dataSize)
    {
        memcpy(_data, m_data + _position, _dataSize);

        SetPosition(_position + _dataSize);

        return _dataSize;
    } 

    memcpy(_data, m_data + _position, difference);

    SetPosition(GetSize());

    return difference;
}

/********************
Write
*********************/
size_t MemPage::Write(const void* _data, size_t _dataSize)
{
    size_t difference;
    
    SetEmpty(false);

    if(m_capacity == GetPosition())
    {
        return 0;
    }

    difference = m_capacity - GetPosition();
    
    if(difference > _dataSize)
    {
        memcpy(m_data + GetPosition(), _data, _dataSize);

        if(GetSize() < (GetPosition() + _dataSize))
        {
            SetSize((GetPosition() + _dataSize));
        }

        SetPosition(GetPosition() + _dataSize);

        return _dataSize;
    } 

    memcpy(m_data + GetPosition(), _data, difference);
    

    if(GetSize() < m_capacity)
    {
        SetSize(m_capacity);
    }

    SetPosition(m_capacity);
    SetFull(true);

    return difference;
}

/********************
Write from position
*********************/
size_t MemPage::Write(const void* _data, size_t _position, size_t _dataSize)
{
    size_t difference;

    SetEmpty(false);

    if(m_capacity <= _position)
    {
        return 0;
    }

    difference = m_capacity - _position;
    
    if(difference > _dataSize)
    {
        memcpy(m_data + _position, _data, _dataSize);

        if(GetSize() < (_position + _dataSize))
        {
            SetSize(_position + _dataSize);
        }

        SetPosition(_position + _dataSize);

        return _dataSize;
    } 

    memcpy(m_data + _position, _data, difference);

    if(GetSize() < m_capacity)
    {
        SetSize(m_capacity);
    }

    SetPosition(m_capacity);

    SetFull(true);

    return difference;
}
