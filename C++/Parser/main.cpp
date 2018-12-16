#include <iostream>

#include "Parser.h"

using namespace std;

int main(int argc, char* argv[])
{
	if(argc < 2)
	{
		cout << "no file name." << endl;
	}
	
	Analyser analyse;
	Parser pars(&analyse);
	
	for(int i = 1 ; i < argc ; ++i)
	{
		pars.Run(argv[i]);
	}
	
//	pars.Print();
}
