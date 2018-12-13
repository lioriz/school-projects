#include <iostream>

#include "parser.h"

using namespace std;

int main(int argc, char* argv[])
{
	if(argc < 2)
	{
		cout << "no file name." << endl;
	}
	
	Parser pars;
	
	for(int i = 1 ; i < argc ; ++i)
	{
		pars.SetName(argv[i]);
		
		pars.Run();
	}
	
	
}
