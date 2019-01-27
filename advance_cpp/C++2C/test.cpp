#include <iostream>
#include <fstream>

using namespace std;

int main()
{
	ifstream cppOut("cppOut.txt");
	ifstream c2cpp("c2cpp.txt");
	int line = 0;
	
	string cppLine, cLine;
	
	while(cppOut.good() || c2cpp.good())
	{
		++line;
		getline(cppOut, cppLine);
		getline(c2cpp, cLine);
		
		if(cppLine != cLine)
		{
			cout << "not good line:" << line << endl;
			cout << "original- " << cppLine << endl;
			cout << "my- " << cLine << endl;
		}
	}
	
	
	return 0;
}
