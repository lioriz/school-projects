#include <stdio.h>
#include <string.h>
#include "string_t.h"

int main()
{
	printf("Hello world\n");
	char str2name[32];
	char shushan[32];
	
	strcpy( str2name, "momo");
	strcpy( shushan, "Shushan");
	
	String_t str1 = String_t(); 

	printf("str2name = %s\n" , str2name);
	String_t str2(str2name);	
	printf("str2 created with char* constructor, m_string = %s\n", str2.GetString() );
	
	printf("str1 created with default constructor, m_string = %s\n" , str1.GetString());
	
	printf("Now setting str1's name to Shushan...\n");
	str1.SetString( shushan );	
	printf("str1 now holds: m_string = %s\n" , str1.GetString());
	
	printf("str1.Length = %d\n" , str1.Length() );
	printf("str2.Length = %d\n" , str2.Length() );
	
	printf("str1.Compare(str2.GetString()) = %d\n" , str1.Compare(str2.GetString()) );
	printf("str2.Compare(str1.GetString()) = %d\n" , str2.Compare(str1.GetString()) );
	printf("str2.Compare(str2.GetString()) = %d\n" , str2.Compare(str2.GetString()) );
	
	
	printf("Reminder: str1 now holds: m_string = %s\n" , str1.GetString());
	printf("Performing: str1 = str2\n");
	str1 = str2;
	printf("str1 now holds: m_string = %s\n" , str1.GetString());
	
	
	printf("Main saying bye bye...\nDjinkyuje!\n");
	
	return 0;
}
