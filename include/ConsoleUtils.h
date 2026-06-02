#ifndef CONSOLE_UTILS_H
#define CONSOLE_UTILS_H

void setCursorPos(int x, int y);
void setColor(int color);
void hideCursor();
void showCursor();
void printLine(int color = 14);

#endif