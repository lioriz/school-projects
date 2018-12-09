#ifndef __STREET_H__
#define __STREET_H__


#include <vector>
using namespace std;

#include "Building_t.h"

template <class TS, class TB> 
class Street_t
{
    public:

        ~Street_t(){}
        Street_t(){}
        Street_t(const TS& _id, const Building_t<TB>& _build);
        Street_t(const Street_t& _street);

        const TS& GetId() const;
        void SetId(const TS& id);
        Street_t& operator=(const Street_t& _street);

        void AddBuilding2Street(Building_t<TB> _build); 
        Building_t<TB>& GetBuilding(TB _buildingId);

    private:
        
        TS ID;
        vector <Building_t<TB> > buildings;
}; 

template <class TS, class TB> 
void Street_t<TS, TB>::SetId(const TS& id)
{
    ID = id;
}

template <class TS, class TB> 
Street_t<TS,TB>::Street_t(const TS& _id, const Building_t<TB>& _build) 
{
    ID = _id;

    buildings.insert (buildings.begin(), _build);

}

template <class TS, class TB> 
Street_t<TS,TB>::Street_t(const Street_t& _street)
{
    ID = _street.ID;
    buildings = _street.buildings;
}

template <class TS, class TB> 
Street_t<TS,TB>& Street_t<TS,TB>::operator=(const Street_t& _street)
{
    ID = _street.ID;
    buildings = _street.buildings;

    return *this;
}

template <class TS, class TB> 
void Street_t<TS,TB>::AddBuilding2Street(Building_t<TB> _build)
{
    buildings.insert (buildings.begin(), _build);
}


template <class TS, class TB> 
Building_t<TB>& Street_t<TS,TB>::GetBuilding(TB _buildingId)
{
    int i;
    Building_t<TB> build;

    for(i = 0 ; i < buildings.size() ; ++i)
    {
        build = buildings[i];

        if(build.ID == _buildingId)
        {
            return build;
        }
    }

    throw;   
}

template <class TS, class TB> 
const TS& Street_t<TS,TB>::GetId() const
{
    return ID;
}

#endif /*__STREET_H__*/