#ifndef __BST_H__
#define __BST_H__
#include "ADTDefs.h"
#include "TreeTraverse.h"

typedef struct Tree Tree;
typedef struct Node Node;

Tree*   TreeCreate();
void    TreeDestroy(Tree* _tree);
ADTErr  TreeInsert(Tree* _tree, int _data);
int     TreeIsDataFound(const Tree* _tree, int _data);
void    TreePrint(const Tree* _tree, TreeTraverse _traverseMode);

#endif /*__BST_H__*/
