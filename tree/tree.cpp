#include "tree.h"

void initializeTree(tree *Tree, int (*compareFunc)(elType a, elType b))
{
    assert(Tree);

    Tree->compareFunc = compareFunc;

}
nodeOfTree* addNodeIncurrectPlace(tree* Tree, elType data)
{
    nodeOfTree *newNode = createNode();
    
    strcpy(newNode->data,data);
    
    nodeOfTree* curectNode = Tree->startNode;

    if (curectNode == NULL)
    {
        Tree->startNode = newNode;
        return newNode;
    }
    while (1)
    {
        if (Tree->compareFunc(curectNode->data, data) > 0)
        {   
            if (curectNode->left)
            {
                curectNode = curectNode->left;
            }
            else
            {
                newNode->parent = curectNode;
                curectNode->left = newNode;
                return newNode;
            }
        }
        else
        {   
            if (curectNode->right)
            {
                curectNode = curectNode->right;
            }
            else
            {
                newNode->parent = curectNode;
                curectNode->right = newNode;
                return newNode;
            }
        }
    }

}
void destroyNode(nodeOfTree* node)
{
    printf("node%sdest", node->data);
    if (node->left)
    {
        destroyNode(node->left);
    }
    if (node->right)
    {
        destroyNode(node->right);
    }
    if(node->parent)
    {
        
        if (node->parent->left == node)
        {
            //printf("\n%p %p", node->parent->left, node);
            node->parent->left = NULL;
            free(node);
        }
        else if (node->parent->right == node)
        {
            node->parent->right = NULL;
            free(node);
        }
        else 
        {
            assert(0);
        }
    }
    else
    {
        free(node);
    }
    //printf("good", node->data);
}
void cleanTree(tree* Tree)
{
    destroyNode(Tree->startNode);     

}
nodeOfTree* addNode(nodeOfTree *parentNode, elType data, char isLeft)
{
    nodeOfTree *newNode = createNode();
    
    strcpy(newNode->data,data);

    newNode->parent = parentNode;

    if (isLeft)
    {
        parentNode->left = newNode;
    }
    else
    {
        parentNode->right = newNode;
    }

    return newNode;
}

void dumpTree(tree* dumpTree, const char* nameDump)
{
    FILE* dump = fopen("svo.txt", "w");

    fprintf(dump, "digraph graphname \n{\nbgcolor=\"#0a0e17\";\nnode [shape=box, style=\"filled,rounded\","
            "color = \"#00fff9\" fillcolor=\"#12172b\", fontcolor = \"#37e4f4\" fontname=\"Comic Sans MS\"];"
            "edge [color=\"#b026ff\", penwidth=1.5, arrowsize=0.8];\n");
    dumpNode(dumpTree->startNode, dump);
    fprintf(dump, "}");
    fclose(dump);
    char bufferForComand[100] = {};
    sprintf(bufferForComand, "dot -Tpng -Gdpi=300 svo.txt -o %s", nameDump);
    system(bufferForComand);
    
}
void makeNodePointerToStr(char *buffer, nodeOfTree *node)
{
    if(node)
    {
        sprintf(buffer, "%p", node);
    }
    else
    {
        strcpy(buffer + 12, "NULL");
    }
}
int dumpNode(nodeOfTree *node, FILE* dump)
{
    //printf("%s\n", node->data);
    static int freeIndex = 0;
    int indexThisElement = freeIndex;
    //printf("%d", freeIndex);
    char bufferForLeftNode[100] = {};
    makeNodePointerToStr(bufferForLeftNode, node->left);
    char bufferForRightNode[100] = {};
    makeNodePointerToStr(bufferForRightNode, node->right);
    char bufferForParentNode[100] = {};
    makeNodePointerToStr(bufferForParentNode, node->parent);

    //printf(bufferForLeftNode);
    fprintf(dump, "z%d [shape=Mrecord,label=\"{parent = %s| data = %s|{left = %3s| right = %s}}\"]\n", 
        bufferForParentNode + 12, freeIndex, node->data, bufferForLeftNode + 12,bufferForRightNode + 12);
    freeIndex++;
    if (node->left != NULL)
    {
        //printf("svo\n");
        fprintf(dump, "z%d -> z%d\n",indexThisElement, dumpNode(node->left, dump));
    }
    if (node->right != NULL)
    {
        //printf("goida\n");
        fprintf(dump, "z%d -> z%d\n",indexThisElement, dumpNode(node->right, dump));
    }
    return indexThisElement;
}

void saveTree(tree *Tree)
{
    FILE* saveTreeFile = fopen("savedTree.txt", "w");

    saveNode(Tree->startNode, saveTreeFile);

    fclose(saveTreeFile);
}

void saveNode(nodeOfTree* node, FILE* save)
{
    fprintf(save, "(");
    

    if(node->left)
        saveNode(node->left, save);

    fprintf(save, "%s", node->data);

    if(node->right)
        saveNode(node->right, save);

    fprintf(save, ")");
}

tree makeNodeFromSave(const char* nameSaveFile)
{
    FILE* save = fopen(nameSaveFile, "r");
    tree Tree = {};

    fgetc(save);
    Tree.startNode = readNode(NULL, 0, save);

    fclose(save);
    return Tree;
}

nodeOfTree* createNode()
{
    return (nodeOfTree*)calloc(1, sizeof(nodeOfTree));
}
nodeOfTree* readNode(nodeOfTree *parentNode, char isLeft, FILE* saveFile)
{
    nodeOfTree* newNode = createNode();
    //printf("howMany\n");
    if (parentNode){
        newNode->parent = parentNode;
        if (isLeft)
        {
            parentNode->left = newNode;
        }
        else
        {
            parentNode->right = newNode;
        }
    }
    char buffer = 0;
    
    if ((buffer = fgetc(saveFile)) == '(')
    {
        
        readNode(newNode, 1 ,saveFile);
        //printf("so");
    }
    else
    {
        //printf("%c\n", buffer);
        ungetc(buffer, saveFile);
    }

    fscanf(saveFile, "%[^()]", &newNode->data);

    
    //printf("%d\n", newNode->data);
    if ((buffer = fgetc(saveFile)) == '(')
    {
        readNode(newNode, 0 ,saveFile);
    }
    else
    {
        //printf("%c\n", buffer);
        ungetc(buffer, saveFile);
    }
    fgetc(saveFile);
    return newNode;
}