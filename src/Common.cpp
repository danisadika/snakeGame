#include "../include/Common.h"

// Alokasi memori nyata untuk variabel global
bool gameOver;
Direction dir;
int score;
int highScore = 0; // Nilai awal rekor
bool isNewHighScore;
Point food;
std::vector<Point> snake;