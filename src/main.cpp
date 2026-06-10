/*---------------------------------------------------------------------------------------------
    Nama Program : main.cpp
    Topik Program : Titik masuk utama program (main entry point) dan pengatur menu utama.
    Kelompok : 6
    Kelas : 2
    Anggota Kelompok :  1. Daniswara Adika Wijaksono - 2505010030
                        2. Praja Satya Dzuhri - 2505010026
                        3. Vidia Febriani - 2505010024
----------------------------------------------------------------------------------------------*/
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