/*---------------------------------------------------------------------------------------------
    Nama Program : SnakeGame.cpp
    Topik Program : Implementasi logika inti game (input loop, update posisi, & render arena).
    Kelompok : 6
    Kelas : 2
    Anggota Kelompok :  1. Daniswara Adika Wijaksono - 2505010030
                        2. Praja Satya Dzuhri - 2505010026
                        3. Vidia Febriani - 2505010024
----------------------------------------------------------------------------------------------*/
#include "../include/SnakeGame.h"
#include "../include/Common.h"
#include "../include/ConsoleUtils.h"
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <cctype>

using namespace std;

void showMainMenu()
{
    system("cls");
    setColor(10);
    cout << "\n";
    cout << "    +===================================+\n";
    cout << "    |      S N A K E   G A M E          |\n";
    cout << "    |        C++ Console Edition        |\n";
    cout << "    +===================================+\n\n";
    cout << "          ~-o-o-o-o-o-o-o-O->\n\n";

    printLine(14);
    setColor(14);
    cout << "    |          M A I N   M E N U        |\n";
    printLine(14);
    setColor(15);
    cout << "    |                                   |\n";
    cout << "    |    [1]  Start Game                |\n";
    cout << "    |    [2]  How to Play               |\n";
    cout << "    |    [3]  Exit                      |\n";
    cout << "    |                                   |\n";
    printLine(14);

    if (highScore > 0)
    {
        setColor(10);
        cout << "\n    High Score Sesi Ini: " << highScore << "\n";
    }

    setColor(11);
    cout << "\n    Tekan angka pilihan (1 / 2 / 3) : ";
    setColor(7);
}

void showHowToPlay()
{
    system("cls");
    setColor(14);
    cout << "\n    +===================================+\n";
    cout << "    |          HOW TO PLAY              |\n";
    cout << "    +===================================+\n\n";

    setColor(11);
    cout << "    KONTROL KEYBOARD :\n";
    setColor(7);
    cout << "    -----------------------------------\n";
    cout << "    W  atau Gerak ke Atas\n";
    cout << "    S  atau Gerak ke Bawah\n";
    cout << "    A  atau Gerak ke Kiri\n";
    cout << "    D  atau Gerak ke Kanan\n\n";

    setColor(11);
    cout << "    SIMBOL DALAM GAME :\n";
    setColor(7);
    cout << "    -----------------------------------\n";
    setColor(14);
    cout << "    O  ";
    setColor(7);
    cout << "= Kepala Ular\n";
    setColor(10);
    cout << "    o  ";
    setColor(7);
    cout << "= Badan Ular\n";
    setColor(12);
    cout << "    @  ";
    setColor(7);
    cout << "= Makanan   (+10 poin per makan)\n";
    setColor(2);
    cout << "    |# ";
    setColor(7);
    cout << "= Dinding\n\n";

    setColor(11);
    cout << "    ATURAN PERMAINAN :\n";
    setColor(7);
    cout << "    -----------------------------------\n";
    cout << "    * Ular bergerak otomatis setelah tombol pertama\n";
    cout << "    * Ular TIDAK bisa berbalik arah 180 derajat\n";
    cout << "    * Makan makanan (@): Skor +10, ular makin panjang\n";
    cout << "    * Tabrak dinding atau badan sendiri = GAME OVER\n";
    cout << "    * High score tersimpan selama program aktif\n\n";

    setColor(10);
    cout << "    Tekan sembarang tombol untuk kembali ke menu...\n";
    setColor(7);
    _getch();
}

void spawnFood()
{
    bool valid;
    do
    {
        valid = true;
        food.x = rand() % WIDTH;
        food.y = rand() % HEIGHT;

        for (const Point &seg : snake)
        {
            if (seg.x == food.x && seg.y == food.y)
            {
                valid = false;
                break;
            }
        }
    } while (!valid);
}

void initGame()
{
    gameOver = false;
    dir = STOP;
    score = 0;
    isNewHighScore = false;
    snake.clear();

    int cx = WIDTH / 2;
    int cy = HEIGHT / 2;
    snake.push_back({cx, cy});
    snake.push_back({cx - 1, cy});
    snake.push_back({cx - 2, cy});

    srand((unsigned int)time(nullptr));
    spawnFood();
}

void processInput()
{
    if (!_kbhit())
        return;

    int key = _getch();
    if (key == 224)
    {
        key = _getch();
        switch (key)
        {
        case 72:
            if (dir != DOWN)
                dir = UP;
            break;
        case 80:
            if (dir != UP)
                dir = DOWN;
            break;
        case 75:
            if (dir != RIGHT)
                dir = LEFT;
            break;
        case 77:
            if (dir != LEFT)
                dir = RIGHT;
            break;
        }
    }
    else
    {
        switch (tolower(key))
        {
        case 'w':
            if (dir != DOWN)
                dir = UP;
            break;
        case 's':
            if (dir != UP)
                dir = DOWN;
            break;
        case 'a':
            if (dir != RIGHT)
                dir = LEFT;
            break;
        case 'd':
            if (dir != LEFT)
                dir = RIGHT;
            break;
        }
    }
}

void update()
{
    if (dir == STOP)
        return;

    Point nextHead = snake[0];
    switch (dir)
    {
    case UP:
        nextHead.y--;
        break;
    case DOWN:
        nextHead.y++;
        break;
    case LEFT:
        nextHead.x--;
        break;
    case RIGHT:
        nextHead.x++;
        break;
    default:
        break;
    }

    if (nextHead.x < 0 || nextHead.x >= WIDTH || nextHead.y < 0 || nextHead.y >= HEIGHT)
    {
        gameOver = true;
        return;
    }

    for (int i = 1; i < (int)snake.size(); i++)
    {
        if (nextHead.x == snake[i].x && nextHead.y == snake[i].y)
        {
            gameOver = true;
            return;
        }
    }

    snake.insert(snake.begin(), nextHead);

    if (nextHead.x == food.x && nextHead.y == food.y)
    {
        score += 10;
        if (score > highScore)
        {
            highScore = score;
            isNewHighScore = true;
        }
        spawnFood();
    }
    else
    {
        snake.pop_back();
    }
}

void render()
{
    int grid[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            grid[y][x] = 0;

    if (food.x >= 0 && food.x < WIDTH && food.y >= 0 && food.y < HEIGHT)
        grid[food.y][food.x] = 3;

    for (int i = (int)snake.size() - 1; i >= 1; i--)
    {
        int sx = snake[i].x, sy = snake[i].y;
        if (sx >= 0 && sx < WIDTH && sy >= 0 && sy < HEIGHT)
            grid[sy][sx] = 1;
    }

    if (!snake.empty())
    {
        int hx = snake[0].x, hy = snake[0].y;
        if (hx >= 0 && hx < WIDTH && hy >= 0 && hy < HEIGHT)
            grid[hy][hx] = 2;
    }

    setCursorPos(0, 0);

    setColor(2);
    cout << "+";
    for (int i = 0; i < WIDTH; i++)
        cout << "-";
    cout << "+\n";

    for (int y = 0; y < HEIGHT; y++)
    {
        setColor(2);
        cout << "|";
        for (int x = 0; x < WIDTH; x++)
        {
            switch (grid[y][x])
            {
            case 0:
                setColor(7);
                cout << ' ';
                break;
            case 1:
                setColor(10);
                cout << 'o';
                break;
            case 2:
                setColor(14);
                cout << 'O';
                break;
            case 3:
                setColor(12);
                cout << '@';
                break;
            }
        }
        setColor(2);
        cout << "|\n";
    }

    setColor(2);
    cout << "+";
    for (int i = 0; i < WIDTH; i++)
        cout << "-";
    cout << "+\n";

    setColor(14);
    cout << " Score  : ";
    setColor(15);
    cout << left << setw(6) << score;
    setColor(14);
    cout << " | Best : ";
    setColor(15);
    cout << left << setw(6) << highScore;
    setColor(14);
    cout << " | Panjang : ";
    setColor(15);
    cout << left << setw(3) << snake.size();
    cout << "  ";
    setColor(7);

    setCursorPos(0, HEIGHT + 3);
    if (dir == STOP)
    {
        setColor(11);
        cout << " >> Tekan W/A/S/D untuk mulai! <<  ";
    }
    else
    {
        cout << "                                                   ";
    }
}

int showGameOver()
{
    system("cls");
    setColor(12);
    cout << "\n\n";
    cout << "    +===================================+\n";
    cout << "    |           G A M E  O V E R        |\n";
    cout << "    +===================================+\n\n";

    printLine(14);
    setColor(14);
    cout << "    |        HASIL PERMAINAN            |\n";
    printLine(14);
    setColor(15);
    cout << "    |  Skor Anda    : " << left << setw(19) << score << "|\n";
    cout << "    |  High Score   : " << left << setw(19) << highScore << "|\n";
    cout << "    |  Panjang Ular : " << left << setw(19) << (int)snake.size() << "|\n";
    printLine(14);

    if (isNewHighScore)
    {
        setColor(10);
        cout << "\n    *** SELAMAT! REKOR BARU TERCIPTA! ***\n";
    }

    cout << "\n";
    printLine(14);
    setColor(15);
    cout << "    |   [1]  Restart Game               |\n";
    cout << "    |   [2]  Kembali ke Main Menu       |\n";
    cout << "    |   [3]  Exit Program               |\n";
    printLine(14);

    setColor(11);
    cout << "\n    Pilih (1 / 2 / 3) : ";
    setColor(7);

    char c;
    do
    {
        c = _getch();
    } while (c != '1' && c != '2' && c != '3');

    return c - '0';
}

void runGame()
{
    system("cls");
    hideCursor();
    initGame();

    while (!gameOver)
    {
        processInput();
        update();
        render();
        Sleep(GAME_SPEED);
    }

    setColor(12);
    setCursorPos(WIDTH / 2 - 5 + 1, HEIGHT / 2 + 1);
    cout << "[ GAME OVER ]";
    Sleep(800);
}

void showExitScreen()
{
    system("cls");
    setColor(10);
    cout << "\n\n";
    cout << "    +===================================+\n";
    cout << "    |   Terima kasih telah bermain!     |\n";
    cout << "    |      Snake Game - C++ Console     |\n";
    cout << "    +===================================+\n";

    if (highScore > 0)
    {
        setColor(14);
        cout << "\n    Rekor terbaik sesi ini : " << highScore << " poin\n";
    }

    setColor(7);
    showCursor();
    Sleep(1800);
}