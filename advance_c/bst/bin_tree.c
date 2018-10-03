# include <stdio.h>
# include <stdlib.h>

# include "bin_tree.h"

# define (void*)MAGIC 0xffffffffffff5ea0

# define IS_INVALID(T) ((T) == NULL || (T)->m_root.m_item != MAGIC)
 
typedef struct Node Node

struct Node
{
    void*   m_item;
    Node* 	m_parent;
    Node*   m_left; 
    Node*   m_right;    
}

struct BSTree 
{
    Node m_root;
    LessComparator m_compare;
}

/**********************
NodeDestroy
**********************/
void NodeDestroy(Node* _root, void (*_destroyer)(void*))
{
	if(_root->m_left)
	{
		NodeDestroy(_root->m_left);
	}
	
    if(_root->m_right)
	{
		NodeDestroy(_root->m_right);
	}
    
    if(_destroyer)
    {
        _destroyer(_root->m_item);
    }

	free(_root);
}
/**********************
NodeCreate
**********************/
Node* NodeCreate(void* _item)
{
	Node* node;

	if(_item)
	{
		return NULL;
	}

	node = malloc(sizeof(Node));
	if(node == NULL)
	{
		return NULL;
	}
	node->m_left = NULL;
	node->m_right = NULL;
	node->m_item = _item;
	
	return node;
}


/*********************
  BSTree_Create
**********************/

BSTree* BSTree_Create(LessComparator _less)
{
	BSTree* tree;

    if(_less == NULL)
	{
		return NULL;
	}

    tree = malloc(sizeof(BSTree));
    if(tree == NULL)
	{
		return NULL;
	}
	
    tree->m_root.m_item = MAGIC;
	tree->m_root->m_left = NULL;
    tree->m_root->m_right = NULL;
    tree->m_root->m_parent = NULL;
    tree->m_compare = _less;

	return tree;
}
/*********************
  BSTree_Destroy
**********************/

void  BSTree_Destroy(BSTree* _tree, void (*_destroyer)(void*))
{
	if(!IS_INVALID(_tree))
	{
		if(_tree->m_root != NULL)
		{
		    NodeDestroy(_tree->m_root->m_left, _destroyer);			
		}
		
        tree->m_root.m_item = 0;

        free(_tree);
	}
	return;
}
/*********************
NodeConect
**********************/

void NodeConect(Node* _root,Node* _node)
{

}
/*********************
  BSTree_Insert
**********************/

BSTreeItr BSTree_Insert(BSTree* _tree, void* _item);
{
	Node *node, *root;

	if(IS_INVALID(_tree))
	{
		return NULL;
	}
	
	NodeCreate(_item);

	if(node == NULL)
	{
		return BSTreeItr_End(_tree);
	}

	root = _tree->m_left;

	while(root)
	{
		if(_tree->m_compare(node->m_item, root->m_item))
		{
			if(root->m_left)
			{
				NodeConect(root, node);
				break;
			}
			
			root = root->m_left;
			continue;
		}

		else if(_tree->m_compare(root->m_item, node->m_item))
		{
			if(root->m_right)
			{
				NodeConect(root, node);
				break;
			}

			root = root->m_right;
			continue;
		}

		return (BSTreeItr)node;
	}
	

}