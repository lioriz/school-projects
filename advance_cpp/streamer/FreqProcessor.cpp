#include <vector>
#include <iomanip>
#include <iostream>
#include <algorithm>

#include "FreqProcessor.h"

struct myPair 
{ 
	std::string str;
	int num;
};

bool myfunction(myPair first, myPair second)
{
	return first.num > second.num;
}

FreqProcessor::FreqProcessor(Tokenizer& _token): 
m_tok(_token)
{
}
		
void FreqProcessor::Process(const std::string& _str)
{
	std::string buff;
	m_tok.Init(_str);
	
	while(m_tok.GetToken(buff))
	{
		++m_words[buff];
	}
}

void FreqProcessor::printBest(int _num) const
{
	std::vector<myPair> vec;
	std::map<std::string, int>::const_iterator it;
	std::vector<myPair>::const_iterator vecIt;
	
	for(it = m_words.begin() ; it != m_words.end() ; ++it)
	{
		myPair pa;
		
		pa.str = it->first;
		pa.num = it->second;
		
		vec.insert(vec.begin(), pa);
	}
	
	std::sort (vec.begin(), vec.end(), myfunction);
	
	for(vecIt = vec.begin() ; vecIt < vec.begin() + _num && vecIt != vec.end() ; ++vecIt)
	{
		std::cout << std::setw(20) << std::setfill('-') << std::left << vecIt->num << std::right << vecIt->str << std::endl;  
	} 	
	
}






