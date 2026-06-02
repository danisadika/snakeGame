/*
 * ================================================================
 *  SNAKE GAME - Console C++
 *  Dibuat menggunakan library standar C++ + Windows API
 *
 *  Cara Kompilasi:
 *   - Code::Blocks : Buat project Console Application, paste kode ini
 *   - VS Code      : g++ snake_game.cpp -o snake_game.exe, lalu jalankan
 *
 *  Catatan: Game ini hanya berjalan di Windows karena menggunakan
 *  <conio.h> dan <windows.h>
 * ================================================================
 */

// ================================================================
//  INCLUDE HEADER
// ================================================================
#include <iostream>   // cout, cin
#include <conio.h>    // _kbhit(), _getch() - input keyboard non-blocking
#include <windows.h>  // Sleep(), SetConsoleTitle(), COORD, dll
#include <cstdlib>    // rand(), srand()
#include <ctime>      // time() - untuk seed random
#include <string>     // string
#include <vector>     // vector<> - menyimpan segmen ular
#include <iomanip>    // setw(), left - formatting output
#include <cctype>     // tolower()

using namespace std;

// ================================================================
//  KONSTANTA GAME
//  Ubah nilai ini untuk mengatur ukuran arena dan kecepatan
// ================================================================
const int WIDTH      = 30;   // Lebar area permainan (kolom)
const int HEIGHT     = 20;   // Tinggi area permainan (baris)
const int GAME_SPEED = 110;  // Delay per frame (ms) - kecil = lebih cepat

// ================================================================
//  ENUM ARAH GERAK
//  Menentukan ke mana ular akan bergerak setiap frame
// ================================================================
enum Direction {
    STOP  = 0,  // Diam (sebelum input pertama)
    UP    = 1,
    DOWN  = 2,
    LEFT  = 3,
    RIGHT = 4
};

// ================================================================
//  STRUCT TITIK KOORDINAT
//  Menyimpan posisi x,y dalam grid permainan
// ================================================================
struct Point {
    int x, y;
};

// ================================================================
//  VARIABEL GLOBAL GAME
//  Diakses oleh semua fungsi game
// ================================================================
bool          gameOver;           // true = game berakhir
Direction     dir;                // Arah gerak ular saat ini
int           score;              // Skor ronde ini
int           highScore = 0;      // Rekor tertinggi (bertahan sepanjang sesi)
bool          isNewHighScore;     // Flag: apakah skor baru memecahkan rekor?
Point         food;               // Posisi makanan
vector<Point> snake;              // Vektor segmen ular [0]=kepala, [1..n]=badan


// ================================================================
//  BAGIAN 1: UTILITAS CONSOLE
//  Fungsi-fungsi pembantu untuk mengatur tampilan console
// ================================================================

// Memindahkan kursor ke posisi (x, y) di console
void setCursorPos(int x, int y) {
    COORD coord;
    coord.X = (SHORT)x;
    coord.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// Mengatur warna teks console
// Referensi kode warna Windows:
//   2  = Hijau gelap  | 7  = Putih abu
//   10 = Hijau terang | 11 = Cyan terang
//   12 = Merah terang | 14 = Kuning terang
//   15 = Putih penuh
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Menyembunyikan kursor berkedip agar tampilan tidak terganggu
void hideCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize   = 1;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

// Menampilkan kursor kembali (dipanggil saat program selesai)
void showCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize   = 1;
    info.bVisible = TRUE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

// Mencetak baris pemisah (garis horizontal)
void printLine(int color = 14) {
    setColor(color);
    cout << "   +-----------------------------------+\n";
}


// ================================================================
//  BAGIAN 2: LAYAR-LAYAR MENU
// ================================================================

// ----------------------------------------------------------------
//  FUNGSI: showMainMenu()
//  Menampilkan layar utama dengan pilihan menu
// ----------------------------------------------------------------
void showMainMenu() {
    system("cls");

    // Judul game
    setColor(10); // Hijau terang
    cout << "\n";
    cout << "   +===================================+\n";
    cout << "   |      S N A K E   G A M E         |\n";
    cout << "   |        C++ Console Edition        |\n";
    cout << "   +===================================+\n\n";

    // ASCII art: ular bergerak ke kanan
    setColor(10);
    cout << "         ~-o-o-o-o-o-o-o-O->\n\n";

    // Kotak menu
    printLine(14); // Kuning
    setColor(14);
    cout << "   |          M A I N   M E N U       |\n";
    printLine(14);
    setColor(15); // Putih
    cout << "   |                                   |\n";
    cout << "   |    [1]  Start Game                |\n";
    cout << "   |    [2]  How to Play               |\n";
    cout << "   |    [3]  Exit                      |\n";
    cout << "   |                                   |\n";
    printLine(14);

    // Tampilkan high score jika sudah ada
    if (highScore > 0) {
        setColor(10);
        cout << "\n   High Score Sesi Ini: " << highScore << "\n";
    }

    // Prompt input
    setColor(11); // Cyan
    cout << "\n   Tekan angka pilihan (1 / 2 / 3) : ";
    setColor(7);
}

// ----------------------------------------------------------------
//  FUNGSI: showHowToPlay()
//  Menampilkan halaman cara bermain
// ----------------------------------------------------------------
void showHowToPlay() {
    system("cls");

    setColor(14);
    cout << "\n";
    cout << "   +===================================+\n";
    cout << "   |          HOW TO PLAY              |\n";
    cout << "   +===================================+\n\n";

    // Kontrol keyboard
    setColor(11);
    cout << "   KONTROL KEYBOARD :\n";
    setColor(7);
    cout << "   -----------------------------------\n";
    cout << "   W  atau  Panah Atas    -> Gerak ke Atas\n";
    cout << "   S  atau  Panah Bawah   -> Gerak ke Bawah\n";
    cout << "   A  atau  Panah Kiri    -> Gerak ke Kiri\n";
    cout << "   D  atau  Panah Kanan   -> Gerak ke Kanan\n\n";

    // Simbol dalam game
    setColor(11);
    cout << "   SIMBOL DALAM GAME :\n";
    setColor(7);
    cout << "   -----------------------------------\n";
    setColor(14); cout << "   O  "; setColor(7); cout << "= Kepala Ular\n";
    setColor(10); cout << "   o  "; setColor(7); cout << "= Badan Ular\n";
    setColor(12); cout << "   @  "; setColor(7); cout << "= Makanan  (+10 poin per makan)\n";
    setColor(2);  cout << "   |# "; setColor(7); cout << "= Dinding\n\n";

    // Aturan
    setColor(11);
    cout << "   ATURAN PERMAINAN :\n";
    setColor(7);
    cout << "   -----------------------------------\n";
    cout << "   * Ular bergerak otomatis setelah tombol pertama\n";
    cout << "   * Ular TIDAK bisa berbalik arah 180 derajat\n";
    cout << "   * Makan makanan (@): Skor +10, ular makin panjang\n";
    cout << "   * Tabrak dinding atau badan sendiri = GAME OVER\n";
    cout << "   * High score tersimpan selama program aktif\n\n";

    setColor(10);
    cout << "   Tekan sembarang tombol untuk kembali ke menu...\n";
    setColor(7);
    _getch(); // Tunggu tombol apapun
}


// ================================================================
//  BAGIAN 3: LOGIKA GAME
// ================================================================

// ----------------------------------------------------------------
//  FUNGSI: spawnFood()
//  Memunculkan makanan di posisi acak yang tidak ditempati ular
// ----------------------------------------------------------------
void spawnFood() {
    bool valid;
    do {
        valid  = true;
        // Makanan muncul di dalam area bermain (bukan di tepi)
        food.x = rand() % WIDTH;
        food.y = rand() % HEIGHT;

        // Pastikan tidak tumpang tindih dengan segmen ular manapun
        for (const Point& seg : snake) {
            if (seg.x == food.x && seg.y == food.y) {
                valid = false;
                break;
            }
        }
    } while (!valid);
}

// ----------------------------------------------------------------
//  FUNGSI: initGame()
//  Mereset semua variabel ke kondisi awal sebelum game mulai
// ----------------------------------------------------------------
void initGame() {
    gameOver      = false;
    dir           = STOP;   // Diam, menunggu input pertama dari pemain
    score         = 0;
    isNewHighScore = false;

    // Kosongkan data ular lama
    snake.clear();

    // Posisi awal: kepala di tengah area + 2 segmen badan di kiri
    int cx = WIDTH / 2;
    int cy = HEIGHT / 2;
    snake.push_back({cx,     cy});   // Kepala
    snake.push_back({cx - 1, cy});   // Badan 1
    snake.push_back({cx - 2, cy});   // Badan 2

    // Inisialisasi random seed berdasarkan waktu
    srand((unsigned int)time(nullptr));
    spawnFood(); // Munculkan makanan pertama
}

// ----------------------------------------------------------------
//  FUNGSI: processInput()
//  Membaca tombol keyboard dan mengubah arah ular
//  Dipanggil setiap frame sebelum update()
// ----------------------------------------------------------------
void processInput() {
    // _kbhit() mengembalikan true jika ada tombol yang ditekan
    // Ini non-blocking, sehingga game tetap berjalan meski tidak ada input
    if (!_kbhit()) return;

    int key = _getch(); // Ambil kode tombol

    if (key == 224) {
        // --- ARROW KEY ---
        // Arrow key mengirim 2 byte: byte pertama = 224 (penanda),
        // byte kedua = kode arah spesifik
        key = _getch(); // Ambil byte kedua
        switch (key) {
            case 72: if (dir != DOWN)  dir = UP;    break; // Arrow Up
            case 80: if (dir != UP)    dir = DOWN;  break; // Arrow Down
            case 75: if (dir != RIGHT) dir = LEFT;  break; // Arrow Left
            case 77: if (dir != LEFT)  dir = RIGHT; break; // Arrow Right
        }
    } else {
        // --- TOMBOL WASD ---
        // tolower() agar huruf besar/kecil diterima
        switch (tolower(key)) {
            case 'w': if (dir != DOWN)  dir = UP;    break;
            case 's': if (dir != UP)    dir = DOWN;  break;
            case 'a': if (dir != RIGHT) dir = LEFT;  break;
            case 'd': if (dir != LEFT)  dir = RIGHT; break;
        }
    }
    // Catatan: ular tidak bisa berbalik 180 derajat (cek `dir != kebalikannya`)
}

// ----------------------------------------------------------------
//  FUNGSI: update()
//  Memperbarui posisi ular dan memeriksa kondisi game
//  Dipanggil setiap frame setelah processInput()
// ----------------------------------------------------------------
void update() {
    // Jika belum ada input, ular tidak bergerak
    if (dir == STOP) return;

    // --- Hitung posisi kepala berikutnya ---
    Point nextHead = snake[0]; // Mulai dari posisi kepala saat ini
    switch (dir) {
        case UP:    nextHead.y--; break; // Y berkurang = naik
        case DOWN:  nextHead.y++; break; // Y bertambah = turun
        case LEFT:  nextHead.x--; break;
        case RIGHT: nextHead.x++; break;
        default: break;
    }

    // --- CEK TABRAKAN DENGAN DINDING ---
    // Dinding berada di luar batas 0..WIDTH-1 dan 0..HEIGHT-1
    if (nextHead.x < 0 || nextHead.x >= WIDTH ||
        nextHead.y < 0 || nextHead.y >= HEIGHT) {
        gameOver = true;
        return;
    }

    // --- CEK TABRAKAN DENGAN BADAN SENDIRI ---
    // Mulai dari indeks 1 (skip kepala sendiri)
    for (int i = 1; i < (int)snake.size(); i++) {
        if (nextHead.x == snake[i].x && nextHead.y == snake[i].y) {
            gameOver = true;
            return;
        }
    }

    // --- GERAKKAN ULAR ---
    // Sisipkan kepala baru di depan (index 0)
    snake.insert(snake.begin(), nextHead);

    // --- CEK APAKAH MAKAN MAKANAN ---
    if (nextHead.x == food.x && nextHead.y == food.y) {
        // Tambah skor
        score += 10;

        // Perbarui high score jika perlu
        if (score > highScore) {
            highScore      = score;
            isNewHighScore = true;
        }

        // Munculkan makanan baru di posisi acak
        spawnFood();

        // EKOR TIDAK DIHAPUS -> ular bertambah panjang 1 segmen

    } else {
        // Tidak makan: hapus ekor agar panjang ular tetap sama
        snake.pop_back();
    }
}

// ----------------------------------------------------------------
//  FUNGSI: render()
//  Menggambar seluruh elemen game ke console setiap frame
// ----------------------------------------------------------------
void render() {
    // === Buat grid buffer 2D ===
    // Ini lebih efisien daripada mencari posisi setiap sel secara langsung
    // Nilai: 0=kosong, 1=badan ular, 2=kepala ular, 3=makanan
    int grid[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            grid[y][x] = 0; // Isi semua dengan kosong dulu

    // Letakkan makanan di grid
    if (food.x >= 0 && food.x < WIDTH && food.y >= 0 && food.y < HEIGHT)
        grid[food.y][food.x] = 3;

    // Letakkan badan ular (dari ekor ke badan, indeks 1 dst)
    for (int i = (int)snake.size() - 1; i >= 1; i--) {
        int sx = snake[i].x, sy = snake[i].y;
        if (sx >= 0 && sx < WIDTH && sy >= 0 && sy < HEIGHT)
            grid[sy][sx] = 1;
    }

    // Letakkan kepala ular (indeks 0), menimpa jika ada tumpang tindih
    if (!snake.empty()) {
        int hx = snake[0].x, hy = snake[0].y;
        if (hx >= 0 && hx < WIDTH && hy >= 0 && hy < HEIGHT)
            grid[hy][hx] = 2;
    }

    // === Gambar ke console ===
    // Pindahkan kursor ke pojok kiri atas agar render selalu di tempat sama
    // (lebih mulus daripada system("cls") yang menyebabkan flicker)
    setCursorPos(0, 0);

    // Border atas: +----...----+
    setColor(2); // Hijau gelap untuk dinding
    cout << "+";
    for (int i = 0; i < WIDTH; i++) cout << "-";
    cout << "+\n";

    // Setiap baris area permainan
    for (int y = 0; y < HEIGHT; y++) {
        setColor(2);
        cout << "|"; // Dinding kiri

        for (int x = 0; x < WIDTH; x++) {
            // Gambar karakter sesuai isi grid
            switch (grid[y][x]) {
                case 0: setColor(7);  cout << ' '; break; // Kosong
                case 1: setColor(10); cout << 'o'; break; // Badan (hijau terang)
                case 2: setColor(14); cout << 'O'; break; // Kepala (kuning)
                case 3: setColor(12); cout << '@'; break; // Makanan (merah terang)
            }
        }

        setColor(2);
        cout << "|\n"; // Dinding kanan
    }

    // Border bawah: +----...----+
    setColor(2);
    cout << "+";
    for (int i = 0; i < WIDTH; i++) cout << "-";
    cout << "+\n";

    // === Info skor di bawah arena ===
    setColor(14); cout << " Score  : ";
    setColor(15); cout << left << setw(6) << score;
    setColor(14); cout << " | Best : ";
    setColor(15); cout << left << setw(6) << highScore;
    setColor(14); cout << " | Panjang : ";
    setColor(15); cout << left << setw(3) << snake.size();
    cout << "  "; // Spasi ekstra agar tidak ada sisa karakter sebelumnya
    setColor(7);

    // Petunjuk kontrol di bawah skor (hanya saat ular diam)
    setCursorPos(0, HEIGHT + 3);
    if (dir == STOP) {
        setColor(11);
        cout << " >> Tekan W/A/S/D atau Arrow Key untuk mulai! <<  ";
    } else {
        setColor(7);
        cout << "                                                   ";
    }
}


// ================================================================
//  BAGIAN 4: GAME OVER & ALUR UTAMA
// ================================================================

// ----------------------------------------------------------------
//  FUNGSI: showGameOver()
//  Menampilkan hasil akhir permainan dan pilihan selanjutnya
//  Return: 1 = Restart, 2 = Main Menu, 3 = Exit
// ----------------------------------------------------------------
int showGameOver() {
    system("cls");

    // Judul GAME OVER dengan warna merah
    setColor(12);
    cout << "\n\n";
    cout << "   +===================================+\n";
    cout << "   |           G A M E  O V E R       |\n";
    cout << "   +===================================+\n\n";

    // Kotak hasil permainan
    printLine(14);
    setColor(14);
    cout << "   |        HASIL PERMAINAN            |\n";
    printLine(14);

    setColor(15);
    // Tampilkan skor dengan field 19 karakter agar kotak rapi
    cout << "   |  Skor Anda    : "
         << left << setw(19) << score      << "|\n";
    cout << "   |  High Score   : "
         << left << setw(19) << highScore  << "|\n";
    cout << "   |  Panjang Ular : "
         << left << setw(19) << (int)snake.size() << "|\n";

    printLine(14);

    // Pesan khusus jika memecahkan rekor
    if (isNewHighScore) {
        setColor(10);
        cout << "\n   *** SELAMAT! REKOR BARU TERCIPTA! ***\n";
    }

    // Pilihan setelah game over
    cout << "\n";
    printLine(14);
    setColor(15);
    cout << "   |   [1]  Restart Game               |\n";
    cout << "   |   [2]  Kembali ke Main Menu       |\n";
    cout << "   |   [3]  Exit Program               |\n";
    printLine(14);

    setColor(11);
    cout << "\n   Pilih (1 / 2 / 3) : ";
    setColor(7);

    // Tunggu sampai input valid
    char c;
    do {
        c = _getch();
    } while (c != '1' && c != '2' && c != '3');

    return c - '0'; // Konversi char ke int (misal '1' -> 1)
}

// ----------------------------------------------------------------
//  FUNGSI: runGame()
//  Loop utama permainan - berjalan sampai gameOver = true
// ----------------------------------------------------------------
void runGame() {
    system("cls");
    hideCursor();
    initGame(); // Reset semua variabel ke kondisi awal

    // === GAME LOOP ===
    // Setiap iterasi = satu "frame" permainan
    while (!gameOver) {
        processInput();    // 1. Baca tombol keyboard
        update();          // 2. Perbarui posisi ular & cek tabrakan
        render();          // 3. Gambar semua elemen ke layar
        Sleep(GAME_SPEED); // 4. Tahan sebentar (mengatur kecepatan)
    }

    // Tampilkan pesan singkat game over di layar game sebelum pindah
    setColor(12);
    // Posisi di tengah-tengah arena (perlu +1 karena ada border kiri/atas)
    setCursorPos(WIDTH / 2 - 5 + 1, HEIGHT / 2 + 1);
    cout << "[ GAME OVER ]";
    Sleep(800); // Tampilkan selama 0.8 detik
}

// ----------------------------------------------------------------
//  FUNGSI: showExitScreen()
//  Pesan perpisahan saat program ditutup
// ----------------------------------------------------------------
void showExitScreen() {
    system("cls");
    setColor(10);
    cout << "\n\n";
    cout << "   +===================================+\n";
    cout << "   |   Terima kasih telah bermain!     |\n";
    cout << "   |      Snake Game - C++ Console     |\n";
    cout << "   +===================================+\n";

    if (highScore > 0) {
        setColor(14);
        cout << "\n   Rekor terbaik sesi ini : " << highScore << " poin\n";
    }

    setColor(7);
    showCursor(); // Kembalikan kursor sebelum keluar
    Sleep(1800);  // Tunggu 1.8 detik sebelum program benar-benar tutup
}


// ================================================================
//  BAGIAN 5: MAIN - Titik masuk program
// ================================================================
int main() {
    // Atur judul window console
    SetConsoleTitle(TEXT("Snake Game - C++ Console"));
    hideCursor();

    bool appRunning = true; // Kontrol loop utama aplikasi

    // ============================================================
    //  LOOP UTAMA APLIKASI
    //  Terus berjalan sampai pemain memilih Exit
    // ============================================================
    while (appRunning) {

        // --- Tampilkan Main Menu dan tunggu pilihan ---
        showMainMenu();
        char menuChoice = _getch();

        switch (menuChoice) {

            case '1': {
                // ------------------------------------------------
                //  MODE GAMEPLAY
                //  Loop ini berjalan selama pemain ingin bermain
                // ------------------------------------------------
                bool inGameSession = true;

                while (inGameSession) {
                    runGame(); // Jalankan satu sesi permainan penuh

                    // Tampilkan game over screen dan ambil pilihan
                    int postGameChoice = showGameOver();

                    switch (postGameChoice) {
                        case 1:
                            // Restart: loop inGameSession akan memanggil
                            // runGame() lagi secara otomatis
                            break;

                        case 2:
                            // Kembali ke Main Menu: keluar dari loop game
                            inGameSession = false;
                            break;

                        case 3:
                            // Exit: keluar dari semua loop
                            inGameSession = false;
                            appRunning    = false;
                            break;
                    }
                }
                break;
            }

            case '2':
                // --- Tampilkan halaman How to Play ---
                showHowToPlay();
                break;

            case '3':
                // --- Keluar dari aplikasi ---
                appRunning = false;
                break;

            // Input selain 1/2/3 diabaikan, loop kembali ke menu
        }
    }

    // Tampilkan layar perpisahan
    showExitScreen();

    return 0;
}

/*
 * ================================================================
 *  RINGKASAN STRUKTUR PROGRAM
 * ================================================================
 *
 *  main()
 *  └── Loop menu utama
 *      ├── showMainMenu()       -> tampilkan pilihan
 *      ├── [1] Loop game session
 *      │   ├── runGame()        -> loop utama game
 *      │   │   ├── initGame()   -> reset variabel
 *      │   │   └── while(!gameOver):
 *      │   │       ├── processInput() -> baca keyboard
 *      │   │       ├── update()       -> gerak + collision
 *      │   │       └── render()       -> gambar ke layar
 *      │   └── showGameOver()   -> hasil + pilihan
 *      ├── [2] showHowToPlay()  -> petunjuk
 *      └── [3] showExitScreen() -> pesan keluar
 *
 * ================================================================
 */