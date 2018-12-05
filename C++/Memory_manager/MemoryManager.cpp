#include "MemoryManager.h"

MemManager::MemManager()
{
    m_position = 0;
    m_empty = true;
    m_full = false;
    m_size = 0;
}

size_t MemManager::Read(void* _data, size_t _size)
{
    return 0;
}

size_t MemManager::Read(void* _data, size_t _position, size_t _size)
{
    return 0;
}

size_t MemManager::Write(const void* _data, size_t _size)
{
    return 0;
}

size_t MemManager::Write(const void* _data, size_t _position, size_t _size)
{
    return 0;
}