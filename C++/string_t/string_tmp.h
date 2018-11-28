#ifndef __STRING_T_H__
#define __STRING_T_H__

class String_t
{
	public:
		/*	Default Constructor	*/
		String_t();
		
		/*	Constructor from char*	*/
		String_t(char* _string);
		
		/*	Copy Constructor	*/
		/*String_t & operator = (const String_t & _string_t );*/
		String_t(const String_t & _string_t );
		/*	Destructor	*/
		~String_t();
		
		/*	Returns the length of the String_t m_string data member	*/
		int Length(); 
		
		/*	Sets String_t's m_string data member to the input char* _string	*/		
		int SetString( const char* _string );
	
	