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
	