#include <string.h>	/*strcpy*/
#include <iostream>/*print*/

using namespace std;

#include "string_t.h"

void StaticFunc(void)
{
    int stat = 1, capacity;
    bool caseFlag;

    while(stat)
    {
        cout << "\n\n" << endl;
        cout << "to get capacity press 1" << endl;
        cout << "to get case flag press 2" << endl;
        cout << "to set capacity press 3" << endl;
        cout << "to set case sensetive flag press 4" << endl;
        cout << "to exit press 0" << endl;

        cin >> stat;

        switch(stat)
        {
            case 0:
                break;

            case 1:
                capacity = String_t::GetCapacity();
                cout << capacity << endl;
                break;

            case 2:
                caseFlag = String_t::GetCaseSensetiveFlag();
                cout << caseFlag << endl;
                break;

            case 3:
                cout << "enter capacity" << endl;
                cin >> capacity;
                String_t::SetCapacity(capacity);
                break;
            
            case 4:
                cout << "for case sensetive press 1 for no case sensetive press 0" << endl;
                cin >> caseFlag;
                String_t::SetCaseSensetiveFlag(caseFlag);
                break;

            default:
                cout << "Invalid input" << endl;
                break;
        }
    }


}



void LogicalFunc(void)
{
    String_t str1;
    String_t str2;
    int stat = 1;
    bool logic;

    cout << "Enter first string" << endl;
    cin >> str1;
    cout << "Enter second string" << endl;
    cin >> str2;

    while(stat)
    {
        cout << "\n\n" << endl;
        cout << "To cheack if first < second press 1" << endl;
        cout << "To cheack if first <= second press 2" << endl;
        cout << "To cheack if first > second press 3" << endl;
        cout << "To cheack if first >= second press 4" << endl;
        cout << "To cheack if first == second press 5" << endl;
        cout << "To cheack if first != second press 6" << endl;
        cout << "To cheack if first < second press 0" << endl;
    
        cin >> stat;

        switch(stat)
        {
            case 0:
                return; 

            case 1:
                logic = (str1 < str2);

                if(logic)
                    cout << "True" << endl;
                else
                    cout << "False" << endl;
                break;

            case 2:
                logic = (str1 <= str2);

                if(logic)
                    cout << "True" << endl;
                else
                    cout << "False" << endl;
                break;

            case 3:
                logic = (str1 > str2);

                if(logic)
                    cout << "True" << endl;
                else
                    cout << "False" << endl;
                break;

            case 4:
                logic = (str1 >= str2);

                if(logic)
                    cout << "True" << endl;
                else
                    cout << "False" << endl;
                break;
            
            case 5:
                logic = (str1 == str2);

                if(logic)
                    cout << "True" << endl;
                else
                    cout << "False" << endl;
                break;
                
            case 6:
                logic = (str1 != str2);

                if(logic)
                    cout << "True" << endl;
                else
                    cout << "False" << endl;
                break;

            default:
                cout << "Invalid input" << endl;
                break;
        }
    }    
}

int main()
{
    String_t str1;
    String_t str2;
    char a[1024], b;

    int stat = 1, check;

    while(stat)
    {
        cout << "\n\n" << endl;
        cout << "To Upper press 1" << endl;
        cout << "To Lower press 2" << endl;
        cout << "To Prepend press 3" << endl;
        cout << "To Operator += (Append) press 4" << endl;
        cout << "For Loggical operators press 5" << endl;
        cout << "To look for substring press 6" << endl;
        cout << "To find index in string press 7" << endl;
        cout << "To Set/get the Capacity & CaseSensetiveFlag press 8" << endl;
        cout << "for first/last occurrence in string press 9" << endl;
        cout << "For () substring operator 10" << endl;
        cout << "To Exit press 0" << endl;
        cin >> stat;

        switch(stat)
        {
            case 0:
                break; 

            case 1:
                cout << "Enter string in Lower case" << endl;
                cin >> str1;
                str1.Upper();
                cout << "The string in Upper:" << str1 << endl;
                break;

            case 2:
                cout << "Enter string in Upper case" << endl;
                cin >> str1;
                str1.Lower();
                cout << "The string in Lower:" << str1 << endl;
                break;

            case 3:
                cout << "Enter first string" << endl;
                cin >> str1;
                cout << "Enter second string" << endl;
                cin >> a;
                str2.SetString(a);
                str1.Prepend(a);
                cout << "second + first =" << str1 << endl;
                str1.Prepend(str2);
                cout << "second + second + first =" << str1 << endl;
                break;

            case 4:
                cout << "Enter first string" << endl;
                cin >> str1;
                cout << "Enter second string" << endl;
                cin >> a;
                str2.SetString(a);
                str1 += a;
                cout << "first + second =" << str1 << endl;
                str1 += str2;
                cout << "first + second + second =" << str1 << endl;
                break;
            
            case 5:
                LogicalFunc();
                break;

            case 6:
                cout << "Enter first string" << endl;
                cin >> str1;
                cout << "Enter second string" << endl;
                cin >> a;
                str2.SetString(a);
                check = str1.MemFunc(a);
                if(check)
                    cout << "Contain" << endl;
                else
                    cout << "Not contain" << endl;

                check = str1.MemFunc(str2);
                if(check)
                    cout << "Contain" << endl;
                else
                    cout << "Not contain" << endl;
                break;

            case 7:
                int len, i;
                cout << "Enter string" << endl;
                cin >> str1;
                cout << "Enter index" << endl;
                cin >> i;
                len = str1.GetLength();
            
                if(i < len && i >= 0)
                {
                    b  = str1[i];
                    cout << b << endl;
                }
                else
                    cout << "Invalid index" << endl;
                break;

            case 8:
                StaticFunc();
                break;

            case 9:
                int first, last;
                char c;
                cout << "Enter a string" << endl;
                cin >> str1;
                cout << "Enter a char" << endl;
                cin >> c;

                first = str1.FirstOccurrence(c);
                last = str1.LastOccurrence(c);

                cout << "first occurrence in " << first << " last occurence in " << last << endl;
                break;

            case 10:
                int start;
                unsigned int subLen;
                char* str;
                cout << "Enter a string" << endl;
                cin >> str1;
                cout << "Enter start" << endl;
                cin >> start;
                cout << "Enter length" << endl;
                cin >> subLen;

                str = str1(start, subLen);
                if(str)
                {
                    cout << "substring " << str << endl;
                }
                else
                {
                    cout << "invalid input" << endl;
                }
                break;



            default:
                cout << "Invalid input" << endl;
                break;

                
                
        }

    }

    return 0;
}