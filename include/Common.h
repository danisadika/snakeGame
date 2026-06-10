/*---------------------------------------------------------------------------------------------
    Nama Program : Common.h
    Topik Program : Deklarasi konstanta game, enum arah, dan variabel global (extern).
    Kelompok : 6
    Kelas : 2
    Anggota Kelompok :  1. Daniswara Adika Wijaksono - 2505010030
                        2. Praja Satya Dzuhri - 2505010026
                        3. Vidia Febriani - 2505010024
----------------------------------------------------------------------------------------------*/
#ifndef COMMON_H
#define COMMON_H

#include <vector>

// Konstanta Game Arena
const int WIDTH = 30;
const int HEIGHT = 20;
const int GAME_SPEED = 110;

// Enumerasi Arah Gerak
enum Direction
{
    STOP = 0,
    UP = 1,
    DOWN = 2,
    LEFT = 3,
    RIGHT = 4
};

// Struktur Koordinat
struct Point
{
    int x, y;
};

// Deklarasi Variabel Global (Menggunakan extern agar bisa diakses file lain)
extern bool gameOver;
extern Direction dir;
extern int score;
extern int highScore;
extern bool isNewHighScore;
extern Point food;
extern std::vector<Point> snake;

#endif