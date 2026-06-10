/*---------------------------------------------------------------------------------------------
    Nama Program : Common.cpp
    Topik Program : Alokasi memori dan inisialisasi nilai awal variabel global permainan.
    Kelompok : 6
    Kelas : 2
    Anggota Kelompok :  1. Daniswara Adika Wijaksono - 2505010030
                        2. Praja Satya Dzuhri - 2505010026
                        3. Vidia Febriani - 2505010024
----------------------------------------------------------------------------------------------*/
#include "../include/Common.h"

// Alokasi memori nyata untuk variabel global
bool gameOver;
Direction dir;
int score;
int highScore = 0; // Nilai awal rekor
bool isNewHighScore;
Point food;
std::vector<Point> snake;