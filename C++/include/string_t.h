#ifndef __STRING_T_H__
#define __STRING_T_H__


class String_t 
{
    public:
    
        ~String_t();                                /*	Destructor	*/
        String_t();                                 /*	Default Constructor	*/
        String_t(const char* _string);              /*	Constructor from char*	*/
        String_t(const String_t & _string_t);       /*	Copy Constructor	*/
        inline int GetLength() const;                      /*	Returns the length of the String_t m_string data member	*/
        int SetString(const char* _string);         /*	Sets String_t's m_string data member to the input char* _string	*/		
        inline const char* GetString() const;              /*	Returns String_t's m_string data member as a const char* 	*/				
        int StringCompare(const String_t& _s) const;/*  Compares a given String_t m_string data member length with the called
                                                        object's m_string data member and returns:
                                                                - 0 - if they are equal.
                                                                - 1 - if the object's m_string is less than _string's.
                                                                - 2 - if _string's m_string is less than the object's.*/
        void PrintString() const;
        void Upper();                               /*  Convert text in to Upper case   */
        void Lower();                               /*  Convert text in to Lower case   */
        const char* Prepend(const char* _str);      /*  Prepend, enter new string befor the old string   */
        String_t& Prepend(const String_t& _str);
        int MemFunc(const String_t& _str) const;          /*  Substring   */
        int MemFunc(const char* _str) const;
        int FirstOccurrence(int _c) const;
        int LastOccurrence(int _c) const;
        
        String_t& operator=(const String_t& _s);    /*  assignment operator */
        const char* operator+=(const char* _str);       /*  Append, enter new string after the old string   */
        String_t& operator+=(const String_t& _str);
        bool operator<(const String_t& _s) const;         /*  Boolian operatot    */
        bool operator<=(const String_t& _s) const;
        bool operator>(const String_t& _s) const;
        bool operator>=(const String_t& _s) const;
        bool operator==(const String_t& _s) const;
        bool operator!=(const String_t& _s) const;
        char operator[](size_t _i) const;                 /*  Index operator  */
        char& operator[](size_t _i);
        String_t& operator()(int _start, unsigned int _len) const;



        inline int GetMyCapacity(void);                            /*  Get String Capacity  */
        inline static int GetCapacity(void);                            /*  Get Class capacity  */
        inline static int SetCapacity(int _capacity);                            /*  Set Class capacity  */
        inline static int GetCaseSensetiveFlag(void);             /*  Get Case sensetive flag  */
        inline static bool SetCaseSensetiveFlag(bool _newCase);                            /*  Set Case sensetive flag  */


    private:
	
		char*	m_string;
        int m_myCapacity;
        int m_len;
		int CreateFrom(const char* _string, bool _new);
        int static CloseTwoPower(int _num);
        static int s_capacity;
        static bool s_caseSenFlag;
};

/********************
GetCaseSensetiveFlag
*********************/
inline int String_t::GetCaseSensetiveFlag(void)
{
    return s_caseSenFlag;
}

/********************
SetCaseSensetiveFlag
*********************/
inline bool String_t::SetCaseSensetiveFlag(bool _newCase)
{
    bool oldCase = s_caseSenFlag;

    s_caseSenFlag = _newCase;

    return oldCase;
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

/********************
GetMyCapacity
*********************/
inline int String_t::GetMyCapacity(void)
{
	return m_myCapacity;
}

/********************
GetLength
*********************/
inline int String_t::GetLength() const
{
	return strlen(m_string);
}

/********************
GetString
*********************/
inline const char* String_t::GetString() const
{
	return m_string;
}

ostream& operator<<(ostream& _os, const String_t& _s);  /*  in stream operator */
istream& operator>>(istream& _is, String_t& _s);  /*  out stream operator */

#endif /*__STRING_T_H__*/