#ifndef __EXPRESSIONTREE_H__
#define __EXPRESSIONTREE_H__

#include <string>

#include "Expression.h"

class ExpressionTree
{
public:
	~ExpressionTree();
	ExpressionTree(const std::string& equesion);
	double Calc();
	
private:
	Expression* m_ex;
};

#endif //__EXPRESSIONTREE_H__
