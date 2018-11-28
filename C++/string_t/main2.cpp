#include <string.h>	/*strcpy*/
#include <iostream>/*print*/

using namespace std;

#include <iostream>/*print*/

using namespace std;

#include "string_t.h"


int main()
{
    String_t str1;
    String_t str2;
    char a[1024], b[1024];

    int stat = 1;

    while(stat)
    {
        cout << "To Upper press 1" << endl;
        cout << "To Lower press 2" << endl;
        cout << "To Append press 3" << endl;
        cout << "To Prepend press 4" << endl;
        cout << "To Exit press 0" << endl;
        cin >> stat;

        switch(stat)
        {
            case 0:
                break; 

            case 1:
                cout << "Enter word in Lower case" << endl;
                cin >> str1;
                str1.Upper();
                cout << "The word in Upper:" << str1 << endl;
                break;

            case 2:
                cout << "Enter word in Upper case" << endl;
                cin >> str1;
                str1.Lower();
                cout << "The word in Lower:" << str1 << endl;
                break;

            case 3:
                cout << "Enter first word" << endl;
                cin >> str1;
                cout << "Enter second word" << endl;
                cin >> a;
                str2.SetString(a);
                str1.Prepend(a);
                cout << "first + second =" << str1 << endl;
                str1.Prepend(str2);
                cout << "first + second + second =" << str1 << endl;
                break;

            case 4:
                cout << "Enter first word" << endl;
                cin >> str1;
                cout << "Enter second word" << endl;
                cin >> a;
                str2.SetString(a);
                str1.Append(a);
                cout << "second + first =" << str1 << endl;
                str1.Append(str2);
                cout << "second + second + first =" << str1 << endl;
                break;
            

            default:
                cout << "Invalid input" << endl;
                break;
        }

    }

    return 0;
}