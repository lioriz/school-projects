#include <string.h>	/*strcpy*/
#include <iostream>/*print*/

using namespace std;

#include "string_t.h"

int main()
{
    String_t str1;
    int capacity;
    
    capacity = String_t::GetCapacity();

    cout << capacity << endl;

    String_t::SetCapacity(5);

    capacity = String_t::GetCapacity();

    cout << capacity << endl;

    cout << "Enter string" << endl;

    cin >> str1;

    capacity = String_t::GetCapacity();

    capacity = str1.GetMyCapacity();

    cout << capacity << endl;

    cout << "first 'a' second 'A'" << endl;
    cout << "case sensetive" << endl;
    cout << "not case sensetive" << endl;
    /*TODO  StringCompare*/
    
    cout << capacity << endl;
    cout << capacity << endl;
    cout << capacity << endl;
    cout << capacity << endl;
    cout << capacity << endl;
    cout << capacity << endl;



    return 0;
}