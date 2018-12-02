#include <stddef.h>

#include "string"

using namespace std;


#include "Car_t.h"

#define CAPACITY 1200
#define TYPE STANDARD

size_t Car_t::ID = 0;

/**************
Default constractor 
**************/
Car_t::Car_t(): m_myID(ID++)
{
    m_name = "";
    m_capacity = CAPACITY;
    m_type = TYPE;
}

/**************
Default from capacity 
**************/
Car_t::Car_t(size_t _capacity): m_myID(ID++)
{
    m_name = "";
    m_capacity = _capacity;
    m_type = TYPE;
}

/**************
Copy constractor 
**************/
Car_t::Car_t(const Car_t& _car): m_myID(ID++)
{
    m_capacity = _car.m_capacity;
    m_type = _car.m_type;
    m_name = _car.m_name;
}

/**************
SetName 
**************/
std::string Car_t::SetName(const std::string& _name)
{
    string oldName = m_name;

    m_name = _name;

    return oldName;    
}

std::string Car_t::SetName(const char* _name)
{
    string oldName = m_name;
    string name = _name;

    m_name = name;

    return oldName;    
}

/**************
operator<
**************/
bool Car_t::operator<(const Car_t& _car) const
{
    if(m_capacity < _car.m_capacity)
    {
        return true;
    }

    return false;
}

/**************
operator>
**************/
bool Car_t::operator>(const Car_t& _car) const
{
    if(m_capacity > _car.m_capacity)
    {
        return true;
    }

    return false;
}


/**************
operator==
**************/
bool Car_t::operator==(const Car_t& _car) const 
{
    if(m_capacity == _car.m_capacity)
    {
        return true;
    }

    return false;
}

/**************
TypeCompare 
**************/
bool Car_t::TypeCompare(const Car_t& _car) const
{
    if(m_type == _car.m_type)
    {
        return true;
    }

    return false;
}
