#include <stddef.h>

#include <iostream>/*print*/

using namespace std;

#include "Car_t.h"
#include "Bus_t.h"

#define LINE 369
#define SEATS 50

/**************
Defaule destructor 
**************/
Bus_t::~Bus_t()
{

}

/**************
Defaule constructor 
**************/
Bus_t::Bus_t()
{
    SetName("Bus");
    m_seats = SEATS;
    m_line = LINE;
}

/**************
constructor capacity
**************/
Bus_t::Bus_t(size_t _capacity): Car_t(_capacity)
{
    SetName("Bus");
    m_seats = SEATS;
    m_line = LINE;
}

/**************
Copy constructor
**************/
Bus_t::Bus_t(Bus_t& _bus): Car_t(_bus)
{
    SetName(_bus.GetName());
    m_seats = SEATS;
    m_line = LINE;
}

/**************
Constructor capacity, line, seats, type 
**************/
Bus_t::Bus_t(size_t _capacity, size_t _line, size_t _seat, GearType _type): Car_t(_capacity)
{
    SetName("Bus");
    m_seats = _seat;
    m_line = _line;
    SetType(_type);
}

/**************
SetLine 
**************/
size_t Bus_t::SetLine(size_t _line)
{
    size_t oldLine = m_line;
    
    m_line = _line;

    return oldLine;
}

/********************
operator <<
*********************/
ostream& operator<<(ostream& _os, const Bus_t& _bus)
{

    _os << "ID: " << _bus.GetID() << " Name: " << _bus.GetName() << " Type(0- standard, 1- automatic): " << _bus.GetType() << " seats: " << _bus.GetSeats() << " line: " << _bus.GetLine() << " capacity: " << _bus.GetCapacity();

    return _os;
}

