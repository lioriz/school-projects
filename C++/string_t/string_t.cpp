#include <string.h>	/*	strcpy	*/
#include <stdio.h>	/*	printf	*/
#include "string_t.h"

char* String_t::CreateFrom( const char* _string)
{
	if ( NULL == _string )
	{
		return NULL;
	}
	
	char* tmpStr = new char[ strlen( _string ) ];
	if ( NULL == tmpStr )
	{
		return NULL;
	}
	
	strcpy( tmpStr, _string );
	
	return tmpStr;
}

/*	Default Constructor */
String_t::String_t()
{
	this->m_string = CreateFrom("Shlomo");
//	strcpy( this->m_string, "Shlomo" );
}

/*	Constructor from char*/	
String_t::String_t(char* _string)
{
	this->m_string = CreateFrom(_string);
}

/*	Destructor	*/
String_t::~String_t()
{
	if ( NULL == this->m_string )
	{
		return;
	} 
	
	printf("Djinbore! Destructor here!\n");
	delete[] this->m_string;
}

String_t::String_t(const String_t & _string_t )
{
	this->m_string = CreateFrom( _string_t.m_string );
	return *this;
}
/*	Copy Constructor */
/*String_t::String_t( const String_t & _string )*/
/*String_t& String_t::operator = (const String_t & _string_t )
{
	if ( this != &_string_t )
	{
		delete[] this->m_string;
		this->m_string = CreateFrom( _string_t.m_string );
		
	}

	return *this;
}*/

/********************************************************************/
/*	Returns the length of the String_t m_string data member	*/
int String_t::Length()
{
	return strlen( this->m_string );
}

/*	Sets String_t's m_string data member to the input char* _string	*/		
int String_t::SetString( const char* _string )
{
	if( NULL == _string )
	{
		return 1;
	}
	
	delete this->m_string;
	this->m_string =  CreateFrom( _string);
	
	return 0;
}

/*	Returns String_t's m_string data member as a const char* 	*/	
const char* String_t::GetString()
{
	return this->m_string;
}

/*	
Compares a given String_t m_string data member length with the called
object's m_string data member and returns:
- 0 - if they are equal.
- 1 - if the object's m_string is less than _string's.
- 2 - if _string's m_string is less than the object's.		 		 
*/
int String_t::Compare(const char* _string)
{
	if( NULL == _string )
	{
		return -1;	/*	Error code	*/
	}
	
	int res = strcmp( this->m_string, _string );
	
	return  res > 0 ? 2 : res < 0 ? 1 : 0; 
}
