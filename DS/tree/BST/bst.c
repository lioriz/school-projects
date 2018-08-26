#include "bst.h"
#include <stdio.h>
#include <stdlib.h>
#define MAGIC 8263452
#define IS_INVALID(V) (V == NULL || V->m_magic != MAGIC)


struct Node
{
    int     m_data;
    Node*   m_left;
    Node*   m_right;
};

struct Tree
{
    Node*	m_root;
    int		m_magic;
};



void TreePrintPreOrder(Node* _root);
void TreePrintInOrder(Node* _root);
void TreePrintPostOrder(Node* _root);
void NodeDestroy(Node* _root);
Node* NodeCreate(int _data);
ADTErr NodeInsert(Node** _root, Node** _node);
int DataFound(Node* _root, int _data);

/**********************
TreeCreate
**********************/
Tree*   TreeCreate()
{
	Tree* tree = malloc(sizeof(Tree));
	if(tree == NULL)
	{
		return NULL;
	}
	tree->m_magic = MAGIC;
	tree->m_root = NULL;
	return tree;
}
/**********************
TreeDestroy
**********************/
void    TreeDestroy(Tree* _tree)
{
	if(!IS_INVALID(_tree))
	{
		if(_tree->m_root != NULL)
		{
		NodeDestroy(_tree->m_root);			
		}
		free(_tree);
	}
	return;
}
/**********************
NodeDestroy
**********************/
void NodeDestroy(Node* _root)
{
	if(_root->m_left)
	{
		NodeDestroy(_root->m_left);
	}
	if(_root->m_right)
	{
		NodeDestroy(_root->m_right);
	}
	_tree->m_magic = 0;
	free(_root);
}

/**********************
TreePrint
**********************/
void    TreePrint(const Tree* _tree, TreeTraverse _traverseMode)
{
	if(IS_INVALID(_tree) || _tree->m_root == NULL)
	{
		printf("ERR_NOT_INITIALIZED\n");
		return;
	}
	switch(_traverseMode)
	{
		case PRE_ORDER:
		TreePrintPreOrder(_tree->m_root);
		break;
		
		case IN_ORDER:
		TreePrintInOrder(_tree->m_root);
		break;
		
		case POST_ORDER:
		TreePrintPostOrder(_tree->m_root);
		break;
		
		default:
		printf("Invalid input.\n");
		break;
	}	
	return;
}
/**********************
TreePrintPreOrder
**********************/
void TreePrintPreOrder(Node* _root)
{
	/*print root*/
	printf("%d\n",_root->m_data);
	/*print left*/
	if(_root->m_left != NULL)
	{
		TreePrintPreOrder(_root->m_left);
	}
	/*print right*/
	if(_root->m_right != NULL)
	{
		TreePrintPreOrder(_root->m_right);
	}
}
/**********************
TreePrintInOrder
**********************/
void TreePrintInOrder(Node* _root)
{
	/*print left*/
	if(_root->m_left != NULL)
	{
		TreePrintInOrder(_root->m_left);
	}
	/*print root*/
	printf("%d\n",_root->m_data);
	/*print right*/
	if(_root->m_right != NULL)
	{
		TreePrintInOrder(_root->m_right);
	}
}
/**********************
TreePrintPostOrder
**********************/
void TreePrintPostOrder(Node* _root)
{
	/*print left*/
	if(_root->m_left != NULL)
	{
		TreePrintPostOrder(_root->m_left);
	}
	if(_root->m_right != NULL)
	{
		TreePrintPostOrder(_root->m_right);
	}
	/*print root*/
	printf("%d\n",_root->m_data);
	/*print right*/
}
/**********************
TreeInsert
**********************/
ADTErr  TreeInsert(Tree* _tree, int _data)
{
	Node*  node;
	if(IS_INVALID(_tree))
	{
		return ERR_NOT_INITIALIZED;
	}
	node = NodeCreate(_data);
	if(node == NULL)
	{
		return ERR_ALLOCATION_FAILED;
	}
	return NodeInsert(&_tree->m_root, &node);
	
}
/**********************
NodeCreate
**********************/
Node* NodeCreate(int _data)
{
	Node* node = malloc(sizeof(Node));
	if(node == NULL)
	{
		return NULL;
	}
	node->m_left = NULL;
	node->m_right = NULL;
	node->m_data = _data;
	return node;
}
/**********************
NodeInsert
**********************/
ADTErr NodeInsert(Node** _rootPointer, Node** _nodePointer)
{
	if(*_rootPointer == NULL)
	{
	*_rootPointer = *_nodePointer;
	return ERR_OK; 
	}
	else if((*_nodePointer)->m_data <(*_rootPointer)->m_data)
	{
		return NodeInsert(&(*_rootPointer)->m_left, _nodePointer);
	}
	else if((*_nodePointer)->m_data > (*_rootPointer)->m_data)
	{
		return NodeInsert(&(*_rootPointer)->m_right, _nodePointer);
	}
	return  ERR_ALREADY_EXISTS;
}

/**********************
TreeIsDataFound
**********************/
int     TreeIsDataFound(const Tree* _tree, int _data)
{
	if(IS_INVALID(_tree))
	{
		return 0;
	}
	return DataFound(_tree->m_root, _data);
}
/**********************
DataFound
**********************/
int DataFound(Node* _root, int _data)
{
	if(_root == NULL)
	{
		return 0;
	}
	else if(_data == _root->m_data)
	{
		return 1;
	}
	else if(_data < _root->m_data)
	{
		return DataFound(_root->m_left, _data);
	}
	else if(_data > _root->m_data)
	{
		return DataFound(_root->m_right, _data);
	}
	return 0;
}




