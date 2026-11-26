#define TX_USE_SPEAK

#include "TXLib.h"
#include <assert.h>
#include "tree.h"
#include <shellapi.h>

const int maxIndexText = 20;
const int numberOfButtons = 7;

const int baseTimeForAnimationOfButton = 2;
const COLORREF fonCollor = RGB(135, 206, 235);

const COLORREF fonColor          = RGB(135, 206, 235);
const COLORREF StartButtonColor  = RGB(231, 76, 60);   
const COLORREF YesNoButtonsColor = RGB(230, 126, 34);  
const COLORREF RetrunButtonColor = RGB(52, 152, 219);
const COLORREF TextColor         = RGB(255, 224, 178);

const int startXWieght = 800;
const int startYHieght = 600;
struct point
{
    double x;
    double y;
};
struct button
{
    point leftUpCorner;
    point rightDownCorner; 
    COLORREF colorOfButton;
    const char* TextOnButton;
    int wasClicked;
    int isActive;
    int buttonIsCovered;
    int timeForAnimation;
    HDC image;
};

struct Text
{
    point leftCorner;
    int isActive;
    char text[500];
};

struct dataForGameLogic
{
    int* phaseOfAcinator;
    int numberOfButtons;
    int* buttonsActiveOnPhases;

    
    tree* treeWithData;
    nodeOfTree* currectNode;

    Text *TextArray;
    button *buttons;
};
enum GamePhases
{
    StartMenu,
    GuessPhase,
    WinPhase,
    AddingNewNodePhase
};

enum indexStartButton
{
    startButton,
    YesButton,
    NoButton,
    ReturnButton,
    ButtonForImages,
    ButtonForAddingNewImage
};
enum TextAraysIndexses
{
    FirstText
};
LRESULT CALLBACK MyWindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void initGameLogic(dataForGameLogic* data, button *buttons);
void addingImages(const char* name);
void DisAciveText(Text *text);
void addPhase(dataForGameLogic *data);
void initGraphics();
void drawAll(dataForGameLogic *data);
void gameProgram();
COLORREF Darken(COLORREF c, double k);
void checkButtonWasClicked(button *buttons);
void StartPhaseGameLogic(dataForGameLogic *data);
void GuessingPhaseGameLogic(dataForGameLogic *data);
void setButtonActivesOnPhase(int* ButtonActivesOnPhase, int arrayOfButtons[][numberOfButtons]);
void winPhase(dataForGameLogic *data);
void setButtonForAnotherPhase(dataForGameLogic* data, int newPhase);
void checkMouseOnbuttons(button *buttons);
void setText(Text *text, int x, int y, const char* str);