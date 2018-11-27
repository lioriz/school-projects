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
	
		/*	Returns String_t's m_string data member as a const char* 	*/				
		const char* GetString();
		
		/*	
			Compares a given String_t m_string data member length with the called
		 	object's m_string data member and returns:
		 		- 0 - if they are equal.
		 		- 1 - if the object's m_string is less than _string's.
		 		- 2 - if _string's m_string is less than the object's.		 		 
		*/
		int Compare(const char* _string);
		
	private:
	
		char*	m_string;
		char* CreateFrom( const char* _string);
		
};

#endif	/*	__STRING_T_H__	*/
