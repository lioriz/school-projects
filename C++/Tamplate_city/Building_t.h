#ifndef __BUILDING_H__
#define __BUILDING_H__

template <class T> 
class Building_t
{
    public:

        ~Building_t(){}
        Building_t(){}
        Building_t(const T& id);
        Building_t(const Building_t& _build);

        const T& GetId() const;
        void SetId(const T& id);
        Building_t& operator=(const Building_t& _build);

    private:
        
        T ID;
}; 

template <class T> void Building_t<T>::SetId(const T& id)
{
    ID = id;
}

template <class T> Building_t<T>::Building_t(const T& id) 
{
    ID = id;
}

template <class T> Building_t<T>::Building_t(const Building_t& _build)
{
    ID = _build.ID;
}

template <class T> const T& Building_t<T>::GetId() const 
{
    return ID;
}

template <class T> Building_t<T>& Building_t<T>::operator=(const Building_t& _build) 
{
    ID = _build.ID;

    return *this;
}

#endif /*__BUILDING_H__*/