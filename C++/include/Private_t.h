#ifndef __PRIVATE_T_H__
#define __PRIVATE_T_H__

class Private_t: public Car_t
{
    public:
        
        Private_t();
        Private_t(size_t _capacity);
        Private_t(Private_t& _private);
        Private_t(size_t _capacity, GearType _type);

        size_t GetSpeed() const;
        
        inline size_t Accelerate();
        inline size_t ReduseSpeed();

    private:

        Private_t& operator=(const Private_t& _car);
        size_t m_speed;
};

ostream& operator<<(ostream& _os, const Private_t& _private);

/**************
Accelerate 
**************/
inline size_t Private_t::Accelerate()
{
    m_speed += 10;

    return m_speed;
}

/**************
ReduseSpeed 
**************/
inline size_t Private_t::ReduseSpeed()
{
    if(m_speed >= 10)
    {
        m_speed -= 10;
    }

    return m_speed;
}


#endif /*__PRIVATE_T_H__*/