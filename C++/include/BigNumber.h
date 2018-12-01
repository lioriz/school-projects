class BigNumber
{
    public:
        
        inline int static GetCapacity();             /*get the value of the global class capacity*/
        inline int static SetCapacity(int _newCapacity);     /*set the value of the global class capacity*/
        
        inline ~BigNumber();
        BigNumber();
        BigNumber(char* _num);
        BigNumber(int _num);
        BigNumber(const BigNumber& _num);
        inline const char* GetNum(void) const;
        int SetNum(const char* _num);

        BigNumber& operator=(const BigNumber& _s);
        BigNumber& operator=(int);
        
        BigNumber& operator+(const BigNumber& _num) const;
        BigNumber& operator-(const BigNumber& _num)const;
        
        bool operator>(const BigNumber& _s) const;
        bool operator<(const BigNumber& _s) const;
        bool operator==(const BigNumber& _s) const;
        bool operator!=(const BigNumber& _s) const;

    private:
        char*       m_bigNum;       /*string number*/
        int         m_len;          /*length of string*/
        static int  s_capacity;     /*minimum global class capacity*/
        int         m_myCapacity;   /*object capacity*/

        int CreateFrom(const char* _num, bool _new);               /*create new string*/
        BigNumber& Plus(const BigNumber& _b) const;
        BigNumber& Minus(const BigNumber& _b) const;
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
inline int BigNumber::GetCapacity(void)
{
    return s_capacity;
}        

/********************
SetCapacity
*********************/
inline int BigNumber::SetCapacity(int _newCapacity)
{
    int oldCapacity = s_capacity;
    
    s_capacity = CloseTwoPower(_newCapacity);

    return oldCapacity;
}

/********************
GetString
*********************/
inline const char* BigNumber::GetNum() const
{
	return m_bigNum;
}