#ifndef __TREEBUILDER_H__
#define __TREEBUILDER_H__

#include <string>
#include <stack>

class Expression;

class TreeBuilder
{
public:
	TreeBuilder(const std::string& equadion);
	Expression* Build();
	
private:
	const std::string& m_equasion;
	std::stack<Expression*> m_expression;
	std::stack<char> m_op;

private:
	void AddNum(double num);
	void AddOp(char op);
	Expression* ClearStack();
};

#endif //__TREEBUILDER_H__
