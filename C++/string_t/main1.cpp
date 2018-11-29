#include <stdio.h>
#include <string.h>
#include <iostream>/*print*/

using namespace std;

#include "string_t.h"

int main()
{
	int a;
	
	String_t str1("Lior");
	String_t str2; 
	
	str2.SetString("Izrael");

	String_t str3(str2); 

	str1.PrintString();
	str2.PrintString();
	str3.PrintString();
    
    a = str1.GetLength();
    printf("%d\n", a);
    a = str2.GetLength();
    printf("%d\n", a); 
    
    a = str1.StringCompare("Lior");
    printf("%d\n", a);
    a = str1.StringCompare("Izrael");
    printf("%d\n", a);
    
    a = str2.StringCompare("Lior");
    printf("%d\n", a);
    a = str2.StringCompare("Izrael");    
    printf("%d\n", a);
        
    str1 = str2;
    str1.PrintString();

    cin  >> str1;
    cout << str1 << endl;

	return 0;
}
