#include <iostream>
#include <map>
#include <algorithm>

using namespace std;

class Max
{
public:
	Max(int& val, int& repatition);
	void operator()(pair<int, int>);

private:
	int& m_val;
	int& m_repetition;
};

Max::Max(int& val, int& repatition): 
m_val(val)
, m_repetition(repatition)
{
	m_repetition = 0;
}

void Max::operator()(pair<int, int> pa)
{
	if(pa.second > m_repetition)
	{
		m_val = pa.first;
		m_repetition = pa.second;
	}
	
	cout << "[" << pa.first << "," << pa.second << "] ";
}





class Domino
{
public:
	bool IsPiramid(int* arr);

private:
	bool IsValid(int level);
	void MaxRepetition(int& val, int& repatition);
	
private:
	map<int, int> m_map;
};

void Domino::MaxRepetition(int& val, int& repatition)
{
	for_each(m_map.begin(), m_map.end(), Max(val, repatition));	
	cout << endl;	
}

bool Domino::IsValid(int level)
{
	int val, repatition;
	
	for(int i = 0 ; i < 2 ; ++i)
	{
		MaxRepetition(val, repatition);
		
		if(repatition < level)
		{
			return false;
		}
		
		m_map[val] -= level;
	}
	return true;
}

bool Domino::IsPiramid(int* arr)
{
	int i;
	
	for(i = 0 ; i < 12 ; ++i)
	{
		++(m_map[ arr[i] ]);
	}
	
	for(i = 3 ; i > 0 ; --i)
	{
		if(!IsValid(i))
		{
			return false;
		}
	}
	
	return true;
}

	


int main()
{
	//int arr[] = {1,2,2,3,3,3,4,4,4,5,5,6};//true
	//int arr[] = {1,2,2,1,3,3,4,4,4,5,5,6};//false
	int arr[] = {1,1,1,1,1,1,1,1,1,1,1,1};//true
	Domino dom;
	
	if(dom.IsPiramid(arr))
	{
		cout << "piramid" << endl;
	}	
	else
	{
		cout << "not" << endl;
	}
	return 0;
}









