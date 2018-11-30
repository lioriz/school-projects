class BigNumber
{
    public:
        ~BigNumber();
        BigNumber();
        BigNumber(char* _num);
        BigNumber(int _num);
        GetNum


    private:
        char*       m_bigNum;       /*string number*/
        int         m_len;          /*length of string*/
        static int  m_capacity;     /*minimum global class capacity*/
        int         m_myCapacity;   /*object capacity*/

        inline int static GetCapacity()             /*get the value of the global class capacity*/
        inline int static SetCapacity(int _cap)     /*set the value of the global class capacity*/
        char* CreateFrom(char* _num);               /*create new string*/
};