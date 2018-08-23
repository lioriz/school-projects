#include "bst.h"
#include "TreeTraverse.h"
#include <stdio.h>
#include <stdlib.h>
#define MAGIC 8263452
#define IS_INVALID(V) (V == NULL || V->m_nagic != MAGIC)


struct Node
{
    int     m_data;
    Node*   m_left;
    Node*   m_right;
};

struct Tree
{
    Node*   m_root;
    int 	m_magic;
};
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
	free(_root);
}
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
	if(!IS_INVALID(_tree)
	{
		if(_tree->m_root != NULL)
		{
		NodeDestroy(_tree->root);			
		}
		free(_tree);
	}
}
/**********************
TreePrint
**********************/
void    TreePrint(const Tree* _tree, TreeTraverse _traverseMode)
{
	
}
/**********************
TreeInsert
**********************/
ADTErr  TreeInsert(Tree* _tree, int _data)
/**********************
TreeIsDataFound
**********************/
int     TreeIsDataFound(const Tree* _tree, int _data)
{
}


