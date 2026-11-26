#include "graphicsForAcinator.h"
#include <windows.h>
#include <sys/stat.h>
#include "aiTest.h"

static WNDPROC OldProc = NULL;

static char fileNameDropped[MAX_PATH] = {};


LRESULT CALLBACK MyWindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_DROPFILES)
    {
        HDROP drop = (HDROP)wParam;
        char filename[MAX_PATH] = {};

        DragQueryFileA(drop, 0, filename, MAX_PATH);
        HDC imageLoaded = txLoadImage(filename);

        if (imageLoaded)
        {
            strcpy(fileNameDropped, filename);
        }
    }
    return CallWindowProc(OldProc, hwnd, msg, wParam, lParam);
}

void initGraphics()
{
    _txWindowStyle |= WS_THICKFRAME | WS_MAXIMIZEBOX | WS_MINIMIZEBOX;
    txCreateWindow(startXWieght, startYHieght);
    freopen("CONOUT$", "w", stdout);
    freopen("CONOUT$", "w", stderr);
    DragAcceptFiles(txWindow(), 1);

    OldProc = txSetWindowsHook(MyWindowProc);
}

void drawAll(dataForGameLogic *data)
{
    
    
    txSetFillColor(TX_LIGHTGRAY);

    RECT rect = {};

    GetClientRect(txWindow(), &rect);

    int px = 1;
    int py = 1;
    for (int i = 0; i < numberOfButtons; i++)
    {
        button *curButton = &data->buttons[i];
        if (!curButton->isActive)
        {
            curButton->timeForAnimation = 0;
            continue;
        
        }

        int decriseSizeOfText = 0;
        if (curButton->timeForAnimation)
        {
            decriseSizeOfText = (baseTimeForAnimationOfButton - curButton->timeForAnimation)*2;
            txSetFillColor(Darken(curButton->colorOfButton, 0.4));
        }
        else if (curButton->buttonIsCovered)
        {
            
            txSetFillColor(Darken(curButton->colorOfButton, 0.8));
        }
        else
        {
            txSetFillColor(curButton->colorOfButton);
        }
        if (!curButton->image)
        {
            txRectangle(curButton->leftUpCorner.x * px + decriseSizeOfText, 
                    curButton->leftUpCorner.y * py + decriseSizeOfText, 
                    curButton->rightDownCorner.x * px- decriseSizeOfText,
                    curButton->rightDownCorner.y * py- decriseSizeOfText);
        
            txSetFillColor(TX_NULL);
            txSetColor(TX_BLACK, 2);
            txRectangle(curButton->leftUpCorner.x* px + decriseSizeOfText, 
                        curButton->leftUpCorner.y* py + decriseSizeOfText, 
                        curButton->rightDownCorner.x* px - decriseSizeOfText,
                        curButton->rightDownCorner.y* py - decriseSizeOfText);
            
            txSetFillColor(TX_BLACK);
            
            txDrawText(curButton->leftUpCorner.x* px + decriseSizeOfText, 
                    curButton->leftUpCorner.y* py + decriseSizeOfText, 
                    curButton->rightDownCorner.x* px - decriseSizeOfText, 
                    curButton->rightDownCorner.y* py - decriseSizeOfText, 
                    curButton->TextOnButton);
        }
        else
        {
            POINT size = txGetExtent(curButton->image); 

            // 5. Выводим масштабированное изображение с помощью StretchBlt
            StretchBlt(
                txDC(),          
                (int)(curButton->leftUpCorner.x* px), 
                (int)(curButton->leftUpCorner.y* py),      
                (int)((curButton->rightDownCorner.x - curButton->leftUpCorner.x)* px), 
                (int)((curButton->rightDownCorner.y - curButton->leftUpCorner.y)* py),      
                curButton->image,           
                0, 0,            
                size.x, size.y,      
                SRCCOPY          
            );
        }
        if (curButton->timeForAnimation)
        {
            curButton->timeForAnimation--;
        }
    }

    for (int i = 0; i < maxIndexText; i++)
    {
        if (data->TextArray[i].isActive)
        {
            txSelectFont("Segoe UI", 32);
            txTextOut(data->TextArray[i].leftCorner.x * px, data->TextArray[i].leftCorner.y* py, data->TextArray[i].text);
        }
    }
}

void checkMouseOnbuttons(button *buttons)
{
    double x = txMouseX();
    double y = txMouseY();
    RECT rect = {};
    GetClientRect(txWindow(), &rect);
    double px = (double)(rect.right-rect.left) / startXWieght;
    double py = (double)(rect.bottom-rect.top) / startYHieght;
    //printf("%lg", py);
    for(int i = 0; i < numberOfButtons; i++)
    {
        if (x > (buttons[i].leftUpCorner.x*px) && x < buttons[i].rightDownCorner.x*px
            && y > buttons[i].leftUpCorner.y*py && y < buttons[i].rightDownCorner.y*py && buttons[i].isActive)
        {
            buttons[i].buttonIsCovered = 1;
        }
        else
        {
            buttons[i].buttonIsCovered = 0;
        }
    }
}
void checkButtonWasClicked(button *buttons)
{
    for(int i = 0; i < numberOfButtons; i++)
    {
        if(buttons[i].buttonIsCovered)
        {
            //printf("%d\n", i);
            buttons[i].wasClicked = 1;
            buttons[i].timeForAnimation = baseTimeForAnimationOfButton;
        }
    }
}

void setButtonForAnotherPhase(dataForGameLogic* data, int newPhase)
{
    for (int i = 0; i< numberOfButtons; i++)
    {
        data->buttons[i].isActive = data->buttonsActiveOnPhases[newPhase * numberOfButtons + i];
    }
}

void setText(Text *text, int x, int y, const char* str)
{
    text->isActive = 1;
    text->leftCorner.x = x;
    text->leftCorner.y = y;
    strcpy(text->text, str);
}
void DisAciveText(Text *text)
{
    text->isActive = 0;
    text->leftCorner.x = -10;
    text->leftCorner.y = -10;
}
void StartPhaseGameLogic(dataForGameLogic *data)
{
    setText(&data->TextArray[FirstText], 300, 100, "Welcome to acinator");

    if(data->buttons[startButton].wasClicked)
    {
        *data->phaseOfAcinator = GuessPhase;
        printf("yapy");
        data->buttons[startButton].wasClicked = 0;
        setButtonForAnotherPhase(data, GuessPhase);
    }
}

void addingImages(const char* name)
{
    //char nameOfFile[100] = {};
    char bufferForNewName[200] = {};
    sprintf(bufferForNewName, "graphics/%s.bmp", name);
    
    HDC image = NULL;

    image = txLoadImage(bufferForNewName);

    if (image)
    {
        remove(bufferForNewName);
        image = NULL;
    }
    
    image = txLoadImage(fileNameDropped);

    rename(fileNameDropped, bufferForNewName);

    FILE* old = fopen(bufferForNewName, "rb");

    struct stat st;
    stat(bufferForNewName, &st);

    //char newNameFile[100] = {};
    //sprintf(newNameFile, "%s.bmp", name);
    FILE* newFileTOcopy = fopen(fileNameDropped, "wb");

    char* buf = (char*)calloc(st.st_size, 1);
    fread(buf, 1, st.st_size, old);
    fwrite(buf, 1, st.st_size, newFileTOcopy);
    fclose(old);
    fclose(newFileTOcopy);
    

    fileNameDropped[0] = 0;
}
void GuessingPhaseGameLogic(dataForGameLogic *data)
{
    static int firstActive = 1;
    char bufferForAnswer = 0;
    if (data->buttons[YesButton].wasClicked)
    {
        bufferForAnswer = 1;
        //printf("yes");
        data->buttons[YesButton].wasClicked = 0;
    }
    if(data->buttons[NoButton].wasClicked)
    {
        //printf("no");
        bufferForAnswer = 2;
        data->buttons[NoButton].wasClicked = 0;
    }

    if (fileNameDropped[0])
    {
        addingImages(data->currectNode->data);
    }
    
    data->TextArray[FirstText].isActive = 1;
    setText(&data->TextArray[FirstText], 200, 500, data->currectNode->data);
    //strcpy(data->TextArray[TextForDataTree].text, data->currectNode->data);
    //data->TextArray[FirstText].leftCorner = {400, 100};
    char bufferForFileName[100] = {};
    sprintf(bufferForFileName, "graphics\\%s.bmp", data->currectNode->data);
    
    if (firstActive)
    {
        //printf(data->currectNode->data);
        txSpeak("\a%s", data->currectNode->data);
        firstActive = 0;
    }
    
    data->buttons[ButtonForImages].image = txLoadImage(bufferForFileName);
    
    if (!data->buttons[ButtonForImages].image)
    {
        //data->buttons[ButtonForImages].image = txLoadImage("graphics\\NULLBlat.bmp");
    }
    data->buttons[ButtonForImages].isActive = (data->buttons[ButtonForImages].image != NULL);
    if(bufferForAnswer == 1)
    {
        firstActive = 1;
        if (!data->currectNode->left)
        {
            *data->phaseOfAcinator = WinPhase;
            setButtonForAnotherPhase(data, WinPhase);
        }
        else
        {
            data->currectNode = data->currectNode->left;
            
        }
    }
    else if(bufferForAnswer == 2)
    {
        firstActive = 1;
        if (!data->currectNode->right)
        {
            *data->phaseOfAcinator = AddingNewNodePhase;
            setButtonForAnotherPhase(data, AddingNewNodePhase);
            DisAciveText(&data->TextArray[FirstText]);
        }
        else
        {
            data->currectNode = data->currectNode->right;
        }
    }
}

void winPhase(dataForGameLogic *data)
{
    static int firstApier = 1;
    //data->TextArray[te]
    if (fileNameDropped[0])
    {
        addingImages(data->currectNode->data);
    }
    if (firstApier)
    {
        txSpeak("\aOH this was Too eise");
        firstApier = 0;
    }
    setText(&data->TextArray[FirstText], 300, 50, "OH this was Too eise");
    char bufferForFileName[100] = {};
    sprintf(bufferForFileName, "graphics\\%s.bmp", data->currectNode->data);
    
    data->buttons[ButtonForImages].image = txLoadImage(bufferForFileName);
    data->buttons[ButtonForImages].isActive = (data->buttons[ButtonForImages].image != NULL);
    if (data->buttons[ReturnButton].wasClicked)
    {
        setButtonForAnotherPhase(data, StartMenu);
        data->buttons[ReturnButton].wasClicked = 0;
        *data->phaseOfAcinator = StartMenu;
        
        data->currectNode = data->treeWithData->startNode;
        firstApier = 1;
    }
}

COLORREF Darken(COLORREF c, double k)
{
    return RGB(GetRValue(c) * k, GetGValue(c) * k, GetBValue(c) * k);
}

void addPhase(dataForGameLogic *data)
{
    static char stepOfAdding = 0;

    if (fileNameDropped[0])
    {
        addingImages(data->currectNode->data);
    }

    if(!stepOfAdding)
    {
        elType bufferForPreviosAnswer = {};
        elType bufferForAnswer = {};
        char bufferForQuestion[3000] = {};

        char bufferForDialogWindow[5000] = {};
        //assert(data->currectNode != NULL);
        strcpy(bufferForPreviosAnswer, data->currectNode->data);

        while (bufferForAnswer[0] == 0)
        {
            strcpy(bufferForAnswer, txInputBox("what that was?"));
        }
        
        
        
        while (bufferForQuestion[0] == 0)
        {
            sprintf(bufferForDialogWindow, "shto otlichaet %s ot %s he is...(if hochesh pomosh ot ai say AI HELP)", bufferForAnswer, bufferForPreviosAnswer);
            strcpy(bufferForQuestion, txInputBox(bufferForDialogWindow));
            
            if (strcmp(bufferForQuestion, "AI HELP") == 0)
            {
                sprintf(bufferForDialogWindow, "You are an expert Akinator question writer. Write ONE short, natural english question answerable as Yes / No ."

                                                "Context:"
                                                "- Category: wars"
                                                "- if answer Yes: %s"
                                                "- if answer NO: %s"

                                                "Rules:"
                                                //"- Maximize information gain; avoid questions with obvious Yes/No answers.
                                                //- Don't repeat asked questions.
                                                //"- Try to come up with questions that apply to more than just this one war."
                                                "- Don't name candidates or ask Is it name?"
                                                "- Prefer common, stable, discriminative traits."
                                                //- Use "Is your character...?" or "Does your character...?"

                                                "Output only the question, ending with ?. If impossible, output: NO_USEFUL_QUESTION, answer",bufferForAnswer, bufferForPreviosAnswer);
                askAI(bufferForDialogWindow, bufferForQuestion);
                printf("%s\n", bufferForQuestion);
                sprintf(bufferForDialogWindow,"%s (its ok?)",bufferForQuestion);
                char bufferForYesNo[20] = {};
                strcpy(bufferForYesNo, txInputBox(bufferForDialogWindow));
                if (bufferForYesNo[0] == 'y')
                {
                    break;
                }
                else
                {
                    bufferForQuestion[0] = 0;
                }
            }
        }

        //addingImages(bufferForAnswer);

        nodeOfTree* nodeParent = data->currectNode->parent;
        destroyNode(data->currectNode);
        
        nodeOfTree* nodeForQuestion = NULL;

        if (nodeParent->left)
        {
            nodeForQuestion = addNode(nodeParent, bufferForQuestion, 0);
        }
        else
        {
            nodeForQuestion = addNode(nodeParent, bufferForQuestion, 1);
        }
        //dumpTree(&Tree2, "z20.png");
        addNode(nodeForQuestion, bufferForAnswer, 1);
        addNode(nodeForQuestion, bufferForPreviosAnswer, 0);
        
        saveTree(data->treeWithData);

        *data->phaseOfAcinator = StartMenu;
        setButtonForAnotherPhase(data, StartMenu);
        data->currectNode = data->treeWithData->startNode;
        data->TextArray[FirstText].isActive = 0;
        //txMessageBox(name, "Приветствие");
    }
}
void setButtonActivesOnPhase(int* ButtonActivesOnPhase, int arrayOfButtons[][numberOfButtons])
{
    for(int i = 0; i < numberOfButtons; i++)
    {
        for(int j = 0; j < numberOfButtons && arrayOfButtons[i][j] > -1; j++)
        {
            ButtonActivesOnPhase[numberOfButtons * i + arrayOfButtons[i][j]] = 1;
        }
    }
}


void gameProgram()
{
    dataForGameLogic data = {};

    button buttons[numberOfButtons] = {
            {{300, 400}, {500, 460}, StartButtonColor,   "Start"},
            {{200, 550}, {380, 590}, YesNoButtonsColor,  "Yes"},
            {{420, 550}, {600, 590}, YesNoButtonsColor,  "No"},
            {{250, 550}, {590, 590}, RetrunButtonColor,  "Return to menu"},
            {{100, 100}, {700, 480}, TX_NULL,  ""},
            {{300, 20}, {500, 70}, YesNoButtonsColor,  "wanna add image?"}
        };

    initGraphics();
    //dataForGameLogic data = {};
    
    buttons[0].isActive = 1;
    

    int* buttonsActivesOnPhases = (int*)calloc(numberOfButtons*numberOfButtons, sizeof(int));
    int arrayOfButtons[numberOfButtons][numberOfButtons] = {{startButton, -1},
                                                            {YesButton, NoButton, -1},
                                                            {ReturnButton, -1},
                                                            {-1},
                                                            };
    setButtonActivesOnPhase(buttonsActivesOnPhases, arrayOfButtons);

    int phaseOfAcinator = StartMenu;
    data.phaseOfAcinator = &phaseOfAcinator;

    tree Tree2 = makeNodeFromSave("savedTree.txt");
    data.treeWithData = &Tree2;
    data.currectNode = Tree2.startNode;
    data.buttonsActiveOnPhases = buttonsActivesOnPhases;
    data.numberOfButtons = numberOfButtons;
    data.TextArray = (Text*)calloc(maxIndexText, sizeof(Text));
    data.buttons = buttons;
    bool pressedNow = 0;
    //buttons[startButton].image = txLoadImage("graphics\\ght.bmp");
    while(1)
    {
        txBegin();
        txSetFillColor(fonCollor);
        txClear();

        //printf("%d\n", buttons[0].isActive);
        switch (*data.phaseOfAcinator)
        {
            case StartMenu:
                StartPhaseGameLogic(&data);
                break;
            case GuessPhase:
                GuessingPhaseGameLogic(&data);
                break;
            case WinPhase:
                winPhase(&data);
                break;
            case AddingNewNodePhase:
                addPhase(&data);
                break;
            default:
                assert(0);
                break;
        }
        
        checkMouseOnbuttons(data.buttons);

        if (txMouseButtons() & 1)
        {
            if (!pressedNow)
            {
                checkButtonWasClicked(data.buttons);
                pressedNow = 1;
            }
            
        }
        else
        {
            pressedNow = 0;
        }

        //StartPhseGameLogic(buttons);
        drawAll(&data);
        if(txGetAsyncKeyState(VK_ESCAPE))
        {
            break;
        }
        txSleep(20);
    }
   

}