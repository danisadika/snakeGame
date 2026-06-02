#include <windows.h>
#include <conio.h>
#include "../include/Common.h"
#include "../include/ConsoleUtils.h"
#include "../include/SnakeGame.h"

int main()
{
    SetConsoleTitle(TEXT("Snake Game - C++ Console"));
    hideCursor();

    bool appRunning = true;

    while (appRunning)
    {
        showMainMenu();
        char menuChoice = _getch();

        switch (menuChoice)
        {
        case '1':
        {
            bool inGameSession = true;
            while (inGameSession)
            {
                runGame();
                int postGameChoice = showGameOver();

                switch (postGameChoice)
                {
                case 1:
                    break; // Loop berlanjut, restart game
                case 2:
                    inGameSession = false; // Kembali ke Main Menu
                    break;
                case 3:
                    inGameSession = false;
                    appRunning = false; // Exit game langsung
                    break;
                }
            }
            break;
        }
        case '2':
            showHowToPlay();
            break;
        case '3':
            appRunning = false;
            break;
        }
    }

    showExitScreen();
    return 0;
}