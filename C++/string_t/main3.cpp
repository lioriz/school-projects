#include <string.h>	/*strcpy*/
#include <iostream>/*print*/

using namespace std;

#include "string_t.h"

int main()
{
    String_t str1, str2;
    int capacity, comp;
    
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

    str1.SetString("a");
    str2.SetString("A");
    String_t::SetCaseSensetiveFlag(1);

    cout << "first 'a' second 'A'" << endl;
    cout << "case sensetive" << endl;
    
    comp = str1.StringCompare(str2);

    cout << comp << endl;

    String_t::SetCaseSensetiveFlag(0);

    cout << "not case sensetive" << endl;
    
    comp = str1.StringCompare(str2);

    cout << comp << endl;

    char c[1024];

    cout << "string out test, enter string with spaces and see whats hapend" << endl;

    cin >> c;

    cout << c << endl;
    
    return 0;
}