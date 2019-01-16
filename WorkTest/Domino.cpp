#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Block
{
public:
	int m_left;
	int m_right;

public:
	void flip();
	bool operator==(const Block& block);
};

void Block::flip()
{
	int tmp = m_left;

	m_left = m_right;
	m_right = tmp;
}

bool Block::operator==(const Block& block)
{
	if(m_left != block.m_left ||
	   m_right != block.m_right)
	{
		return false;
	}
	
	return true;
}


class Domino
{
public:
	bool IsPiramid(int* arr);

private:
	bool RemovePair(Block& pair);
	bool AddPair(const Block& pair);
	bool ReOrder(int count, vector<Block>& vec);
	void Init(int* arr);
	
private:
	vector<Block> m_block;
	vector<Block> m_pair; 
};


void Domino::Init(int* arr)
{
	Block block;
	int i, j;

	for(i = 0 ; i < 12 ; ++i)
	{
		if(i % 2)
		{
			block.m_right = arr[i];
			m_block.push_back(block);
		}
		else
		{
			block.m_left = arr[i];
		}
	}
	
	for(i = 0 ; i < 6 ; ++i)
	{
		block = m_block[i];
		
		for(j = i + 1 ; j < 6 ; ++j)
		{
			if(block == m_block[j])
			{
				m_pair.push_back(block);
				continue;
				//pair duplication;
			}
			else
			{
				(m_block[j]).flip();
				
				if(block == m_block[j])
				{
					m_pair.push_back(block);
					continue;
					//pair duplication;
				}
			}
		}
	}
}

bool Domino::IsPiramid(int* arr)
{
	int i;
	
	Init(arr);
	
	if(m_pair.empty())
	{
		cout << "no pair" << endl;
		
		return false;
	}
	
	vector<Block>::iterator itp;
	
	for(itp = m_pair.begin() ; itp != m_pair.end() ; ++itp)
	{
		RemovePair(*itp);
		
		cout << "New iteration" << endl;
		cout << "[" << itp->m_left << "," << itp->m_right << "]" << endl; 
		
		for(i = 0 ; i < 24 ; ++i)
		{
			vector<Block> vec;
			
			ReOrder(i, vec);
			
			if(itp->m_left != vec[0].m_right)
			{
				if(itp->m_left != vec[0].m_left)
				{
					continue;
				}
				
				vec[0].flip();
			}
			
			if(itp->m_right != vec[1].m_left)
			{
				if(itp->m_right != vec[1].m_right)
				{
					continue;
				}
				
				vec[1].flip();
			}
			
			if(vec[0].m_left != vec[2].m_right &&
			   vec[0].m_left != vec[2].m_left)
			{
				continue;
			}
			
			if(vec[1].m_right != vec[3].m_left &&
			   vec[1].m_right != vec[3].m_right)
			{
				continue;
			}
			
			return true;
		}
		
		AddPair(*itp);
	}
	
	return false;
}

bool Domino::RemovePair(Block& pair)
{
	vector<Block>::iterator it, tmp;
	
	for(it = m_block.begin() ; it != m_block.end() ; ++it)
	{
		if(*it == pair)
		{
			m_block.erase(it);
			break;
		}
		else
		{
			pair.flip();
				
			if(*it == pair)
			{	
				m_block.erase(it);
				break;
			}
		}
	}
	
	for(it = m_block.begin() ; it != m_block.end() ; ++it)
	{
		cout << "hi" << endl;
		if(*it == pair)
		{
			cout << "hallo" << endl;
			m_block.erase(it);
			break;
		}
		else
		{
			pair.flip();
				
			if(*it == pair)
			{	
				m_block.erase(it);
				break;
			}
		}
	}
	
	return true;
}

bool Domino::AddPair(const Block& pair)
{
	m_block.push_back(pair);
	m_block.push_back(pair);
	
	return true;
}

bool Domino::ReOrder(int count, vector<Block>& vec)
{
	vec.clear();
	int i;
	
	i = count / 6;
	
	vec.push_back(m_block[i]);
	
	switch(count % 6)
	{
		case 0:
			vec.push_back(m_block[(i + 1) % 4]);
			vec.push_back(m_block[(i + 2) % 4]);
			vec.push_back(m_block[(i + 3) % 4]);
			break;
		
		case 1:
			vec.push_back(m_block[(i + 2) % 4]);
			vec.push_back(m_block[(i + 1) % 4]);
			vec.push_back(m_block[(i + 3) % 4]);
			break;
		
		case 2:
			vec.push_back(m_block[(i + 1) % 4]);
			vec.push_back(m_block[(i + 3) % 4]);
			vec.push_back(m_block[(i + 2) % 4]);
			break;

		case 3:
			vec.push_back(m_block[(i + 3) % 4]);
			vec.push_back(m_block[(i + 1) % 4]);
			vec.push_back(m_block[(i + 2) % 4]);
			break;
			
		case 4:
			vec.push_back(m_block[(i + 2) % 4]);
			vec.push_back(m_block[(i + 3) % 4]);
			vec.push_back(m_block[(i + 1) % 4]);
			break;

		case 5:
			vec.push_back(m_block[(i + 3) % 4]);
			vec.push_back(m_block[(i + 2) % 4]);
			vec.push_back(m_block[(i + 1) % 4]);
			break;
	}
	
	for(i = 0 ; i < 4 ; ++i)
	{
		cout << "[" << (vec[i]).m_left << "," << (vec[i]).m_right << "] "; 
	}
	
	cout << endl;
	
	return true;
}

	

int main()
{
	//int arr[] = {1,2,3,4,5,6,2,3,4,5,3,4};//true
	//int arr[] = {1,2,2,1,3,3,4,4,4,5,5,6};//false
	//int arr[] = {1,1,1,1,1,1,1,1,1,1,1,1};//true
	//int arr[] = {1,1,1,1,1,1,1,1,1,1,2,0};//false
	
	//int arr[] = { 5, 3, 2, 3, 2, 4, 6, 4, 1, 6, 2, 4};
   	//int arr[] = { 2, 4, 3, 2, 4, 6, 5, 3, 2, 4, 6, 1};
   	//int arr[] = { 4, 3, 3, 2, 5, 4, 1, 2, 3, 4, 5, 6 };
   	//int arr[] = { 4, 3, 3, 2, 5, 4, 1, 2, 3, 4, 5, 6 };
   	//int arr[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 13};
   	//int arr[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
   	int arr[] = { 8, 1, 3, 6, 1, 8, 4, 9, 4, 8, 3, 1};
   	//int arr[] = { 1, 1, 3, 6, 1, 8, 4, 9, 4, 8, 3, 1};
	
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









