class BigNumber
{
    public:
        inline ~BigNumber();
        BigNumber();
        BigNumber(char* _num);
        BigNumber(int _num);
        BigNumber(const BigNumber& _num);
        inline const char* GetNum() const;
        int SetNun(const char* _string);

        bool operator=(const BigNumber& _s);
        bool operator=(int);
        bool operator>(const String_t& _s) const;
        bool operator<(const String_t& _s) const;
        bool operator==(const String_t& _s) const;

    private:
        char*       m_bigNum;       /*string number*/
        int         m_len;          /*length of string*/
        static int  s_capacity;     /*minimum global class capacity*/
        int         m_myCapacity;   /*object capacity*/

        inline int static GetCapacity()             /*get the value of the global class capacity*/
        inline int static SetCapacity(int _cap)     /*set the value of the global class capacity*/
        char* CreateFrom(char* _num,bool _new);               /*create new string*/
        char* CreateFrom(int _num,bool _new);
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