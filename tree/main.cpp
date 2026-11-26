#include <stdio.h>
#include "tree.h"
#include <random>
int compareFunc(int a, int b)
{
    return a-b;
}
int main()
{
    tree Tree2 = makeNodeFromSave("savedTree.txt");
    //printf("svo");
    dumpTree(&Tree2, "z148.png");
    nodeOfTree* currectNode = Tree2.startNode;
    int bufferForAnswer = 0;
    while (1)
    {
        printf("%s\n(y/n)\n", currectNode->data);

        bufferForAnswer = getchar();
        getchar();
        if (bufferForAnswer == 'y')
        {
            if (!currectNode->left)
            {
                printf("it was too esie\n");
                break;
            }
            currectNode = currectNode->left;
        }
        else if(bufferForAnswer == 'n')
        {
            if (!currectNode->right)
            {
                printf("blat\n");
                elType bufferForPreviosAnswer = {};
                elType bufferForAnswer = {};
                elType bufferForQustinon = {};//uluchit graphiky
                //zvuk kartinli

                strcpy(bufferForPreviosAnswer, currectNode->data);
                printf("what that was?\n");
                scanf(" %200[^\n]", bufferForAnswer);
                printf("shto otlichaet %s ot %s, he is...\n",bufferForAnswer, bufferForPreviosAnswer);
                scanf(" %200[^\n]", bufferForQustinon);
               // dumpTree(&Tree2, "z40.png");
                nodeOfTree* nodeParent = currectNode->parent;
                destroyNode(currectNode);
                
                //printf("%p\n", Tree2.startNode->left);
                nodeOfTree* nodeForQuestion = NULL;
                //dumpTree(&Tree2, "z10.png");
                //printf("itsSomethingHere\n");
                if (nodeParent->left)
                {
                    nodeForQuestion = addNode(nodeParent, bufferForQustinon, 0);
                }
                else
                {
                    nodeForQuestion = addNode(nodeParent, bufferForQustinon, 1);
                }
                //dumpTree(&Tree2, "z20.png");
                addNode(nodeForQuestion, bufferForAnswer, 1);
                addNode(nodeForQuestion, bufferForPreviosAnswer, 0);
                //nodeOfTree* newQuestionNode = createNode();

                break;
            }
            currectNode = currectNode->right;
        }
    }
    //printf("%s", Tree2.startNode->data);
    //dumpTree(&Tree1, "z1.png");
    dumpTree(&Tree2, "z2.png");
    saveTree(&Tree2);
    //printf("%s", Tree2.startNode->data);
}