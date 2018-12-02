#include <stddef.h>
#include <string>

#include <iostream>/*print*/

using namespace std;

#include "Car_t.h"
#include "Private_t.h"


/**************
Default constructor 
**************/
Private_t::Private_t()
{

    SetName("Privet"); 
    m_speed = 0;
}

/**************
constructor capacity 
**************/
Private_t::Private_t(size_t _capacity): Car_t(_capacity)
{
    SetName("Privet");
    m_speed = 0;
}

/**************
constractor capacity, name, type 
**************/
Private_t::Private_t(size_t _capacity, GearType _type): Car_t(_capacity)
{
    SetType(_type);
    SetName("Privet");
    m_speed = 0;
}


/**************
Copy constractor 
**************/
Private_t::Private_t(Private_t& _private): Car_t(_private)
{
    SetType(_private.GetType());
    SetName(_private.GetName());
    m_speed = 0;
}

size_t Private_t::GetSpeed() const 
{
    return m_speed;
}

/********************
operator <<
*********************/
ostream& operator<<(ostream& _os, const Private_t& _private)
{

    _os << "ID: " << _private.GetID() << " Name: " << _private.GetName() << " Type(0- standard, 1- automatic): " << _private.GetType() << " speed: " << _private.GetSpeed() << " capacity: " << _private.GetCapacity();

    return _os;
}
