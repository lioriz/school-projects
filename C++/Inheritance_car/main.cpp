#include <stddef.h>

#include "string"

#include <iostream>/*print*/

using namespace std;

#include "Car_t.h"
#include "Private_t.h"
#include "Bus_t.h"


void Private(void)
{
    GearType type;
    int tmpType, mode = 1;
    size_t capacity; 
    
    cout << "enter capacity" << endl;
    cin >> capacity;

    cout << "enter type (0- standard, 1- automatic)" << endl;
    cin >> tmpType;

    type = (tmpType == 1) ? AUTOMATIC : STANDARD;

    Private_t car(capacity, type);
    
    while(mode)
    {
        cout << "1: to accelerate" << endl;
        cout << "2: to decrece speed" << endl;
        cout << "0: to exit" << endl;

        cin >> mode;

        switch(mode)
        {
            case 0:
                return;
            
            case 1:
                car.Accelerate();

                cout << car << endl;

                break;

            case 2:
                car.ReduseSpeed();

                cout << car << endl;

                break;
        }

    }

}

void Bus(void)
{
    GearType type;
    int tmpType, mode = 1;
    size_t capacity, line, seats; 
    
    cout << "enter capacity" << endl;
    cin >> capacity;

    cout << "enter line number" << endl;
    cin >> line;

    cout << "enter number of seats" << endl;
    cin >> seats;

    cout << "enter type (0- standard, 1- automatic)" << endl;
    cin >> tmpType;

    type = (tmpType == 1) ? AUTOMATIC : STANDARD;

    Bus_t bus(capacity, line, seats, type);
    
    while(mode)
    {
        cout << "1: to set new line number" << endl;
        cout << "2: to get line number" << endl;
        cout << "0: to exit" << endl;

        cin >> mode;

        switch(mode)
        {
            case 0:
                return;
            
            case 1:
                cout << "enter line number" << endl;
                cin >> line;

                bus.SetLine(line);

                cout << bus << endl;

                break;

            case 2:
                cout << bus << endl;

                break;
        }

    }

}

int main()
{
    int mode = 1;
    
    while(mode)
    {
        cout << "1: To play with private car" << endl;
        cout << "2: To play with bus" << endl;
        cout << "0: Exit" << endl;

        cin >> mode;

        switch(mode)
        {
            case 0:
                return 0;

            case 1:
                Private();
                break;

            case 2:
                Bus();
                break;

            default:
                cout << "Invalid input" << endl;
                break;
        }

    }



    return 0;
}