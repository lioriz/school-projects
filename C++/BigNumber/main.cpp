#include <string.h>	/*strcpy*/
#include <iostream>/*print*/

using namespace std;

#include "BigNumber.h"

#define MAX_NUM 1024

void InitTest()
{
    BigNumber num1;
    int check;
    char str[MAX_NUM];
    
    cout << "Enter positive number as object" << endl;
    cin >> num1;
    cout << "Enter positive number as string" << endl;
    cin >> str;
    cout << "Enter positive number as int" << endl;
    cin >> check;

    BigNumber num2(str), num3(check);

    cout << "big number cin >> object: " << num1 << endl;
    cout << "big number from string: " << num2 << endl;
    cout << "big number from int: " << num3 << endl;

}



void StaticFunc(void)
{
    int stat = 1, capacity;

    while(stat)
    {
        cout << "\n\n" << endl;
        cout << "to get capacity press 1" << endl;
        cout << "to set capacity press 2" << endl;
        cout << "to exit press 0" << endl;

        cin >> stat;

        switch(stat)
        {
            case 0:
                return;

            case 1:
                capacity = BigNumber::GetCapacity();
                cout << capacity << endl;
                break;

            case 2:
                cout << "enter capacity" << endl;
                cin >> capacity;
                BigNumber::SetCapacity(capacity);
                break;
            
            default:
                cout << "Invalid input" << endl;
                break;
        }
    }


}



void LogicalFunc(void)
{
    BigNumber num1, num2;
    int stat = 1;
    bool logic;

    cout << "Enter first number" << endl;
    cin >> num1;
    cout << "Enter second number" << endl;
    cin >> num2;

    while(stat)
    {
        cout << "\n\n" << endl;
        cout << "To cheack if first < second press 1" << endl;
        cout << "To cheack if first > second press 2" << endl;
        cout << "To cheack if first == second press 3" << endl;
        cout << "To exit 0" << endl;
    
        cin >> stat;

        switch(stat)
        {
            case 0:
                return; 

            case 1:
                logic = (num1 < num2);

                if(logic)
                    cout << "True" << endl;
                else
                    cout << "False" << endl;
                break;

            case 2:
                logic = (num1 > num2);

                if(logic)
                    cout << "True" << endl;
                else
                    cout << "False" << endl;
                break;

            case 3:
                logic = (num1 == num2);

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

void PlusOperator(void)
{
    BigNumber num1, num2, num3;
    
    cout << "Enter first number" << endl;
    cin >> num1;
    cout << "Enter second number" << endl;
    cin >> num2;

    num3 = num1 + num2;

    cout << "\nfirst + second  " << num3 << endl;
}

void MinusOperator(void)
{
    BigNumber num1, num2, num3;
    
    cout << "Enter first number" << endl;
    cin >> num1;
    cout << "Enter second number" << endl;
    cin >> num2;

    num3 = num1 - num2;

    cout << "\nfirst - second  " << num3 << endl;
}


int main()
{
    BigNumber num1;
    int stat = 1;

    while(stat)
    {
        cout << "\n\n" << endl;
        cout << "For create test press 1" << endl;
        cout << "For Logical operators press 2" << endl;
        cout << "To Set/get the Capacity press 3" << endl;
        cout << "For + operator press 4" << endl;
        cout << "For - operator press 5" << endl;
        cout << "To Exit press 0" << endl;
        cin >> stat;

        switch(stat)
        {
            case 0:
                break; 

            case 1:
                InitTest();

                break;

            case 2:
                LogicalFunc();
                break;

            case 3:
                StaticFunc();
                break;
            
            case 4:
                PlusOperator();
                break;

            case 5:
                MinusOperator();
                break;

            default:
                cout << "Invalid input" << endl;
                break;
        }

    }

    return 0;
}