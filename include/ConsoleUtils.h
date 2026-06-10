/*---------------------------------------------------------------------------------------------
    Nama Program : ConsoleUtils.h
    Topik Program : Deklarasi fungsi utilitas manipulasi tampilan konsol Windows.
    Kelompok : 6
    Kelas : 2
    Anggota Kelompok :  1. Daniswara Adika Wijaksono - 2505010030
                        2. Praja Satya Dzuhri - 2505010026
                        3. Vidia Febriani - 2505010024
----------------------------------------------------------------------------------------------*/
#ifndef CONSOLE_UTILS_H
#define CONSOLE_UTILS_H

void setCursorPos(int x, int y);
void setColor(int color);
void hideCursor();
void showCursor();
void printLine(int color = 14);

#endif