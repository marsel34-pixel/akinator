#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

typedef char elType[200];

struct nodeOfTree
{
    elType data;
    
    nodeOfTree* left;
    nodeOfTree* right;

    nodeOfTree* parent;
};

struct tree
{
    nodeOfTree* startNode;

    int(*compareFunc)(elType a, elType b);

    //FILE* dumpFile;
};


nodeOfTree* createNode();
void cleanTree(tree* Tree);
void destroyNode(nodeOfTree* node);
void dumpTree(tree* dumpTree, const char* nameDump);
void saveTree(tree *Tree);
void saveNode(nodeOfTree* node, FILE* save);
tree makeNodeFromSave(const char* nameSaveFile);
nodeOfTree* readNode(nodeOfTree *parentNode, char isLeft, FILE* saveFile);
nodeOfTree* addNodeIncurrectPlace(tree* Tree, elType data);
nodeOfTree* addNode(nodeOfTree *parentNode, elType data, char isLeft);
int dumpNode(nodeOfTree *node, FILE* dump);
void initializeTree(tree *Tree, int (*compareFunc)(elType a, elType b));