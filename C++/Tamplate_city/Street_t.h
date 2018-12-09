#include <vector>
using namespace std;


template <class T1, class T2> 
class Street_t
{
    public:

        ~Street_t(){}
        Street_t(){}
        Street_t(const T1& _id, const T2& _build)
        Street_t(const Street_t& _street) {ID = _street.ID;}

        const T1& GetId() const {return ID;};
        void SetId(const T1& id);
        Street_t& operator=(const Street_t& _street) {ID = _street.ID;}

        void AddBuilding2Street() 
        GetBuilding

    private:
        
        T1 ID;
        vector <T2> buildings;
}; 

template <class T1, class T2> void Street_t<T1, T2>::SetId(const T1& id)
{
    ID = id;
}

template <class T1, class T2> Street_t<T1,T2>::Street_t(const T1& _id, const T2& _build) 
{
    
    ID = id;

}