#include <iostream>

#include "ExpressionTree.h"
#include "TreeBuilder.h"

class ExpressionTreeException: public std::exception
{
};


//TODO write function!!
bool IsValid(const std::string& equesion)
{
	return true;
}


ExpressionTree::~ExpressionTree()
{
	delete m_ex;
}
ExpressionTree::ExpressionTree(const std::string& equesion)
{
	if(!IsValid(equesion))
	{
		throw ExpressionTreeException(); 		
	}
	
	TreeBuilder tb(equesion);
	
	m_ex = tb.Build();
}

double ExpressionTree::Calc()
{
	double retval;
	
	try
	{
		retval = m_ex->Calc();
	}
	catch(ExpressionException)
	{
		std::cout << "divide by zero" << std::endl;
		return __DBL_MAX__;
	}
	
	return retval;
}
