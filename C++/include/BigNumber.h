class BigNumber
{
    public:
        inline ~BigNumber();
        BigNumber();
        BigNumber(char* _num);
        BigNumber(int _num);
        BigNumber(const BigNumber& _num);

        BigNumber& operator=(const BigNumber& _s);
        BigNumber& operator=(int);
        bool operator>(const String_t& _s) const;
        bool operator<(const String_t& _s) const;
        bool operator==(const String_t& _s) const;

    private:
        char*       m_bigNum;       /*string number*/
        int         m_len;          /*length of string*/
        static int  s_capacity;     /*minimum global class capacity*/
        int         m_myCapacity;   /*object capacity*/

        inline int static GetCapacity()             /*get the value of the global class capacity*/
        inline int static SetCapacity(int _newCapacity)     /*set the value of the global class capacity*/
        char* CreateFrom(char* _num,bool _new);               /*create new string*/
        int static CloseTwoPower(int _num);
};

ostream& operator<<(ostream& _os, const BigNumber& _num);  /*  in stream operator */
istream& operator>>(istream& _is, BigNumber& _num);  /*  out stream operator */

/*********************
default destractor 
**********************/
BigNumber::~BigNumber()
{
    delete[] m_bigNum;
}

/********************
GetCapacity
*********************/
inline int String_t::GetCapacity(void)
{
    return s_capacity;
}        

/********************
SetCapacity
*********************/
inline int String_t::SetCapacity(int _newCapacity)
{
    int oldCapacity = s_capacity;
    
    s_capacity = CloseTwoPower(_newCapacity);

    return oldCapacity;
}