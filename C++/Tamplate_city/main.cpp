#include "Building_t.h"
#include "Street_t.h"

int main()
{
    Building_t <int> building1(1);
    Street_t <int, int> street1;

    building1.SetId(2);

    street1.AddBuilding2Street(building1);

    

    return 0;
}