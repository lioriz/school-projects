# include <stdio.h>
# include <stdlib.h>

# include "bin_tree.h"

# define MAGIC (void*)0xffffffffffff5ea0

# define IS_INVALID(T) ((T) == NULL || (T)->m_root.m_item != MAGIC)

enum side {RIGHT = 0, LEFT}; 

typedef struct Node Node;

struct Node
{
    void*   m_item;
    Node* 	m_parent;
    Node*   m_left; 
    Node*   m_right;    
};

struct BSTree 
{
    Node m_root;
    LessComparator m_compare;
};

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
	tree->m_root.m_left = NULL;
    tree->m_root.m_right = NULL;
    tree->m_root.m_parent = NULL;
    tree->m_compare = _less;

	return tree;
}

/*********************
  BSTree_Destroy
**********************/
void  BSTree_Destroy(BSTree* _tree, void (*_destroyer)(void*))
{
	Node *node, *nodeToFree;
	
	if(!IS_INVALID(_tree))
	{
		node = 	(Node*)BSTreeItr_Begin(_tree);	

		while(node != (Node*)BSTreeItr_End(_tree))
		{
			nodeToFree = node;
			node = (Node*)BSTreeItr_Next((BSTreeItr)node);

			if(_destroyer)
			{
				_destroyer(nodeToFree->m_item);
			}

			free(nodeToFree);
		}

        _tree->m_root.m_item = 0;

        free(_tree);
	}
	return;
}

/*********************
NodeConnect
**********************/
void NodeConnect(Node* _root, Node* _node, int _left)
{
	_node->m_parent = _root;
	
	if(_left)
	{
		_root->m_left = _node;
	}
	else
	{
		_root->m_right = _node;
	}
}

/*********************
Insertion
**********************/
BSTreeItr Insertion(BSTree* _tree, Node* _root, Node* _node)
{
	while(_root)
	{
		if(_tree->m_compare(_node->m_item, _root->m_item))
		{
			if(!_root->m_left)
			{
				NodeConnect(_root, _node, LEFT);
				break;
			}
			
			_root = _root->m_left;
			continue;
		}

		else if(_tree->m_compare(_root->m_item, _node->m_item))
		{
			if(!_root->m_right)
			{
				NodeConnect(_root, _node, RIGHT);
				break;
			}

			_root = _root->m_right;
			continue;
		}

		return BSTreeItr_End(_tree);
	}
	return (BSTreeItr)_node;
}

/*********************
  BSTree_Insert
**********************/
BSTreeItr BSTree_Insert(BSTree* _tree, void* _item)
{
	Node *node;

	if(IS_INVALID(_tree))
	{
		return NULL;
	}
	
	node = NodeCreate(_item);

	if(node == NULL)
	{
		return BSTreeItr_End(_tree);
	}

	return Insertion(_tree, _tree->m_root.m_left, node);
}

/*********************
 BSTree_FindFirst
**********************/
BSTreeItr BSTree_FindFirst(const BSTree* _tree, PredicateFunction _predicate, void* _context)
{
	Node *node, *end;

	if(IS_INVALID(_tree) || _predicate == NULL || _context == NULL)
	{
		return NULL;
	}

	node = (Node*)BSTreeItr_Begin(_tree);
	end = (Node*)BSTreeItr_End(_tree);

	while(node != end)
	{
		if(!_predicate(node->m_item, _context))
		{
			break;
		}
		node = (Node*)BSTreeItr_Next((BSTreeItr)node);
	}	
	return (BSTreeItr)node;
}

/*********************
 BSTreeItr_Begin
**********************/
BSTreeItr BSTreeItr_Begin(const BSTree* _tree)
{
	const Node* first;

	if(IS_INVALID(_tree))
	{
		return NULL;
	}

	for(first = &_tree->m_root ; first->m_left != NULL ; first = first->m_left)
	{}
	
	return (BSTreeItr)first;
}

/*********************
 BSTreeItr_End
**********************/
BSTreeItr BSTreeItr_End(const BSTree* _tree)
{
	if(IS_INVALID(_tree))
	{
		return NULL;
	}

	return (BSTreeItr)&_tree->m_root;
}
/*********************
 BSTreeItr_Equals
**********************/
int BSTreeItr_Equals(BSTreeItr _a, BSTreeItr _b)
{
	return (char*)_a - (char*)_b;
}

/*********************
BSTreeItr_Next
**********************/
BSTreeItr BSTreeItr_Next(BSTreeItr _it)
{
	Node *next;

	if(_it == NULL)
	{
		return NULL;
	}

	next = (Node*)_it;

	if(next->m_right)
	{
		for(next = next->m_right ; next->m_left != NULL ; next = next->m_left)
		{}
	}
	else
	{
		for( ; next->m_parent->m_parent != NULL || next != next->m_parent->m_left ; next = next->m_parent)
		{}

		next = next->m_parent;
	}

	return (BSTreeItr)next;
}
/*********************
BSTreeItr_Prev
**********************/
BSTreeItr BSTreeItr_Prev(BSTreeItr _it)
{
	Node *prev;

	if(_it == NULL)
	{
		return NULL;
	}

	prev = (Node*)_it;

	if(prev->m_left)
	{
		for(prev = prev->m_left ; prev->m_right != NULL ; prev = prev->m_right)
		{}
	}
	else
	{
		for( ; next != next->m_parent->m_right ; next = next->m_parent)
		{
			if(next->m_parent->m_parent == NULL)
			{
				return _it;
			}
		}

		next = next->m_parent;
	}

	return (BSTreeItr)prev;
}

/*********************
BSTreeItr_Remove
**********************/
void* BSTreeItr_Remove(BSTreeItr _it)
{
	
}











