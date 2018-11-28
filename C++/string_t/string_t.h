#ifndef __STRING_T_H__
#define __STRING_T_H__


class String_t 
{
    public:
    
        ~String_t();                                /*	Destructor	*/
        String_t();                                 /*	Default Constructor	*/
        String_t(const char* _string);                    /*	Constructor from char*	*/
        String_t(const String_t & _string_t);       /*	Copy Constructor	*/
        int GetLength() const;                      /*	Returns the length of the String_t m_string data member	*/
        int SetString(const char* _string);         /*	Sets String_t's m_string data member to the input char* _string	*/		
        const char* GetString() const;              /*	Returns String_t's m_string data member as a const char* 	*/				
        int StringCompare(const String_t& _s) const;/*  Compares a given String_t m_string data member length with the called
                                                        object's m_string data member and returns:
                                                                - 0 - if they are equal.
                                                                - 1 - if the object's m_string is less than _string's.
                                                                - 2 - if _string's m_string is less than the object's.*/
        void PrintString() const;
        String_t& operator=(const String_t& _s);    /*  assignment operator */
        void Upper();                               /*  Convert text in to Upper case   */
        void Lower();                               /*  Convert text in to Lower case   */
        const char* Prepend(const char* str);
        String_t& Prepend(const String_t& str);
        const char* Append(const char* str);
        String_t& Append(const String_t& str);

    
    private:
	
		char*	m_string;
		char* CreateFrom( const char* _string);
	
};

ostream& operator<<(ostream& _os, const String_t& _s);  /*  in stream operator */
istream& operator>>(istream& _is, String_t& _s);  /*  out stream operator */

#endif /*__STRING_T_H__*/