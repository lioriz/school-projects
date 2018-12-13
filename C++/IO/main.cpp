#include <string>
#include <stdio.h>
#include <iostream>

#include "Exception.h" 
#include "virtIO_t.h"
#include "asciiIO_t.h"
#include "binIO_t.h"

using namespace std;


void WriteToFile(virtIO_t* _file, int _type)
{
	switch(_type)
	{
		case 0:
			cout << "give me a number" << endl;
			
			int i;
			
			cin >> i;
			
			*_file << i;
	
	}

}

void ReadToFile(virtIO_t* _file, int _type)
{


}

int TypeChoice()
{
	int choice = 1;
	while(choice)
	{
		cout << "0: int. " << endl;
		cout << "1: unsigned int. " << endl;
		cout << "2: char. " << endl;
		cout << "3: unsigned char. " << endl;
		cout << "4: short. " << endl;
		cout << "5: unsigned short. " << endl;
		cout << "6: long. " << endl;
		cout << "7: unsigned long. " << endl;
		cout << "8: float. " << endl;
		cout << "9: double. " << endl;
		cout << "10: void*. " << endl;
		
		cin >> choice;
		
		if(choice >= 0 && choice <= 10)
		{
			return choice;
		}
		
		cout << "invalid input" << endl;
		
	}
	
	return 0;	
}




int main()
{
/*	
	int choice = 1, type;
	virtIO_t* file;
	
	while(choice)
	{
		cout << "0: exit. " << endl;
		cout << "1: binIO. " << endl;
		cout << "2: asciiIO. " << endl;
		
		cin >> choice;
		
		switch(choice)
		{
			case 0:
				return 0;
				
			case 1:
				file = new binIO_t("Test.txt", virtIO_t::WRITE);
				choice = 0;
				break;
				
			case 2:
				file = new asciiIO_t("Test.txt", virtIO_t::WRITE);
				choice = 0;
				break;
				
			default:
				cout << "invalid input" << endl;
		}
	}
	
	choice = 1;
	
	while(choice)
	{
		cout << "0: exit. " << endl;
		cout << "1: <<. " << endl;
		cout << "2: >>. " << endl;
		cout << "3: open. " << endl;
		cout << "4: close. " << endl;
		cout << "5: get len. " << endl;
		cout << "6: get name. " << endl;
		cout << "7: get mode. " << endl;
		cout << "8: set mode. " << endl;
		cout << "9: set position. " << endl;
		
		cin >> choice;
		
		switch(choice)
		{
			case 0:
				return 0;
				
			case 1:
				type = TypeChoice();
				WriteToFile(file, type);
				break;
				
			case 2:
				type = TypeChoice();
				ReadToFile(file, type);
				break;
				
			default:
				cout << "invalid input" << endl;
		}
		
	
	}		 
	
	
	
	
	
*/
	
	
	
	
	try
    {
		int in[] = {1,2,3}, out[3];
		//double in = 10, out = 0;
	
		binIO_t asf("asciiTest.txt", asciiIO_t::WRITE);
		
		asf.OpenFile();
		
		asf << (void*)in, (sizeof(in));
		
		asf.CloseFile();
		
		asf.SetMode(asciiIO_t::READ);
		
		asf.OpenFile();
		
		asf.SetPosition(0);
		
		asf >> (void*)out, (sizeof(in));
		
		cout << out[0] << out[1] << out[2] << endl;
		
	
    }
    
    catch(Exception_t<virtIO_t::FileStatus>& _ex)
    {
        cout << "file " << _ex.GetFile() << " line " << _ex.GetLine() << " description " <<  _ex.GetDescription() << " return val " << _ex.GetVal() << endl; 
    }
	
	
	
	return 0;
}





