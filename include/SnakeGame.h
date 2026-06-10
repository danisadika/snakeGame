/*---------------------------------------------------------------------------------------------
    Nama Program : SnakeGame.h
    Topik Program : Deklarasi class utama SnakeGame dan fungsi inti mekanisme gameplay.
    Kelompok : 6
    Kelas : 2
    Anggota Kelompok :  1. Daniswara Adika Wijaksono - 2505010030
                        2. Praja Satya Dzuhri - 2505010026
                        3. Vidia Febriani - 2505010024
----------------------------------------------------------------------------------------------*/
#ifndef SNAKE_GAME_H
#define SNAKE_GAME_H

void showMainMenu();
void showHowToPlay();
void spawnFood();
void initGame();
void processInput();
void update();
void render();
int showGameOver();
void runGame();
void showExitScreen();

#endif