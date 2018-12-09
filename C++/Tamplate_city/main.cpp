#include "Building_t.h"
#include "Street_t.h"
#include "City_.h"

int main()
{
    Building_t <int> building1(1);
    Street_t <int, int> street1;
    City_t <int,int,int> city1;

    building1.SetId(2);

    street1.AddBuilding2Street(building1);

    city1.AddStreet2City(street1);

    

    return 0;
}