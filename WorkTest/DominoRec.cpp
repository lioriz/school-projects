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
	bool IsValid();
	void Init(int* arr);
	bool PeramidRec(int change);
	
private:
	vector<Block> m_block;
};


static void Swap(vector<Block>& vec, int i1, int i2)
{
	Block tmp = vec[i1];
	
	vec[i1] = vec[i2];
	
	vec[i2] = tmp;
}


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
}


bool Domino::IsPiramid(int* arr)
{
	Init(arr);
	
	return PeramidRec(5);
}

bool Domino::PeramidRec(int change)
{
	int i;
	vector<Block> vec = m_block;
	
	if(change == 0)
	{
		for(i = 0 ; i < 6 ; ++i)
		{
			cout << "[" << (m_block[i]).m_left << "," << (m_block[i]).m_right << "] "; 
		}
	
		cout << endl;
	
		return IsValid();
	}
	
	for(i = change ; i >= 0 ; --i)
	{
		Swap(vec, i, change);
		
		m_block = vec;
		
		if(PeramidRec(change - 1))
		{
			return true;
		}
	}
	
	return false;
}

bool Domino::IsValid()
{
	if(!(m_block[0] == m_block[4]))
	{
		m_block[4].flip();
		if(!(m_block[0] == m_block[4]))
		{
			return false;
		}
	}
	
	if(m_block[0].m_left != m_block[1].m_right)
	{
		if(m_block[0].m_left != m_block[1].m_left)
		{
			return false;
		}
		
		m_block[1].flip();
	}
	
	if(m_block[0].m_right != m_block[2].m_left)
	{
		if(m_block[0].m_right != m_block[2].m_right)
		{
			return false;
		}
		
		m_block[2].flip();
	} 
	
	if(m_block[1].m_left != m_block[3].m_right &&
	   m_block[1].m_left != m_block[3].m_left)
	{
		return false;
	}
	
	if(m_block[2].m_right != m_block[5].m_right &&
       m_block[2].m_right != m_block[5].m_left)
	{
		return false;
	}
	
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
   	//int arr[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 13};//FALSE
   	//int arr[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
   	//int arr[] = { 8, 1, 3, 6, 1, 8, 4, 9, 4, 8, 3, 1};
   	int arr[] = { 1, 1, 3, 6, 1, 8, 4, 9, 4, 8, 3, 1};//FALSE
	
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










