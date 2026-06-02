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