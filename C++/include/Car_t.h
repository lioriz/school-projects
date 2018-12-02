#ifndef __CAR_T_H__
#define __CAR_T_H__

typedef enum
{
    STANDARD = 0,
    AUTOMATIC
}GearType;


class Car_t
{
    public:

        Car_t();
        Car_t(size_t _capacity);
        Car_t(const Car_t& _car);
        
        inline const std::string& GetName(void) const;
        inline GearType GetType(void) const;
        inline size_t GetCapacity(void) const;
        inline size_t GetID(void) const;

        bool operator<(const Car_t& _car) const;
        bool operator>(const Car_t& _car) const;
        bool operator==(const Car_t& _car) const; 

        bool TypeCompare(const Car_t& _car) const;

    protected:

        inline ~Car_t();
        std::string SetName(const std::string& _name);
        std::string SetName(const char* _name);
        inline GearType SetType(GearType _type);
        inline size_t SetCapacity(GearType _capacity);

    private:

        static size_t ID; 
        const size_t m_myID;
        size_t m_capacity;
        std::string m_name;
        GearType m_type;

        Car_t& operator=(const Car_t& _car);
};

/**************
Default destractor 
**************/
inline Car_t::~Car_t()
{
    
}

/**************
GetName 
**************/
inline const std::string& Car_t::GetName(void) const
{
    return m_name; 
}

/**************
GetType 
**************/
inline GearType Car_t::GetType(void) const
{
    return m_type;
}

/**************
GetCapacity 
**************/
inline size_t Car_t::GetCapacity(void) const
{
    return m_capacity;
}

/**************
GetID
**************/
inline size_t Car_t::GetID(void) const
{
    return m_myID;
}

/**************
SetType
**************/
inline GearType Car_t::SetType(GearType _type)
{
    GearType oldType = m_type;

    m_type = _type;

    return oldType;
}

/**************
SetCapacity 
**************/
inline size_t Car_t::SetCapacity(GearType _capacity)
{
    size_t oldCapacity;

    m_capacity = _capacity;

    return oldCapacity;
}


#endif /*__CAR_T_H__*/