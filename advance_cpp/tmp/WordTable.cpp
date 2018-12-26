#include <map>
#include <iostream>     
#include <fstream>
#include <string>

using namespace std;


class bestTen
{
	public:
		~bestTen();
		bestTen();
		Run(const string _fileName);
		
	private:
		map<string, int> 			m_wordContainer;
		multimap<int, string> 		m_mostOccur;
	
	
}

bestTen::Run(const string _fikeName)
{
	ifstream file(_fileName);
	multimap<int, string>::iterator it;
	pair<map<string,int>::iterator, bool> ret;
	int numOfRepetition;
	string word;
	
	while(file >> word)
	{
		ret = m_wordContainer.insert(pair<string, int>(word, 1));
		
		if (ret.second == false)
		{
			++wordContainer[word];
			numOfRepetition = m_wordContainer[word];
		}
		
		if(mostOccur.size() < 10)
		{
			m_mostOccur.insert(pair<int, string>(1, word));
		}
		else
		{
			it = mostOccur.end();
			
			--it;
			
			if(it->first < numOfRepetition)
			{
				mostOccur.erase(it);
				
				mostOccur.insert(pair<int, string>(numOfRepetition, word));
			}
		}
	}
	
}




int main()
{
	
	
	ofstream outFile("bestTen.txt", ifstream::out);
	
	for(it = mostOccur.begin() ; it != mostOccur.end() ; ++it)
	{
		outFile << it->second << " - " << it->first << endl; 
	}
	
	
	
	
	return 0;
}

