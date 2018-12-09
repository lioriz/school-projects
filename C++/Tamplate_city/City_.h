#ifndef __CITY_H__
#define __CITY_H__


#include <vector>
using namespace std;

#include "Street_t.h"

template <class TC, class TS, class TB> 
class City_t
{
    public:

        ~City_t(){}
        City_t(){}
        City_t(const City_t& _city);

        const TC& GetId() const;
        void SetId(const TC& id);
        City_t& operator=(const City_t& _street);

        void AddStreet2City(Street_t<TS,TB> _street);
        City_t<TC,TS,TB>& GetStreet(TS _streetId);

    private:
        
        TC ID;
        vector <Street_t<TS,TB> > streets;
}; 

template <class TC, class TS, class TB> 
void City_t<TC, TS, TB>::SetId(const TC& id)
{
    ID = id;
}

template <class TC, class TS, class TB> 
City_t<TC,TS,TB>::City_t(const City_t& _city)
{
    ID = _city.ID;
    streets = _street.streets;
}

template <class TC, class TS, class TB> 
City_t<TC,TS,TB>& City_t<TC,TS,TB>::operator=(const City_t& _city)
{
    ID = _city.ID;
    streets = _street.streets;

    return *this;
}

template <class TC, class TS, class TB> 
void City_t<TC,TS,TB>::AddStreet2City(Street_t<TS,TB> _street)
{
    streets.insert (streets.begin(), _street);
}


template <class TC, class TS, class TB> 
City_t<TC,TS,TB>& City_t<TC,TS,TB>::GetStreet(TS _streetId)
{
    int i;
    Street_t<TS, TB> street;

    for(i = 0 ; i < streets.size() ; ++i)
    {
        street = streets[i];

        if(street.ID == _streetId)
        {
            return street;
        }
    }

    throw;   
}

template <class TC, class TS, class TB> 
const TC& City_t<TC,TS,TB>::GetId() const
{
    return ID;
}

#endif /*__CITY_H__*/