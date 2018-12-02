#ifndef __BUS_T_H__
#define __BUS_T_H__

class Bus_t: public Car_t
{
    public:
        
        ~Bus_t();
        Bus_t();
        Bus_t(size_t _capacity);
        Bus_t(Bus_t& );
        Bus_t(size_t _capacity, size_t _line, size_t _seat, GearType _type);

        inline size_t GetLine() const;
        inline size_t GetSeats() const;

        size_t SetLine(size_t _line);

    private:

        size_t m_seats;
        size_t m_line;

};

ostream& operator<<(ostream& _os, const Bus_t& _bus);

/**************
GetLine 
**************/
inline size_t Bus_t::GetLine() const
{
    return m_line;
}

/**************
GetSeats
**************/
inline size_t Bus_t::GetSeats() const
{
    return m_seats;
}



#endif /*__BUS_T_H__*/