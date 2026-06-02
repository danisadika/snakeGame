# Snake Game - C++ Console Edition

Game Ular klasik yang berjalan di dalam Windows Console, ditulis menggunakan bahasa C++ standar dan Windows API. Proyek ini dirancang menggunakan arsitektur multi-file yang modular (memisahkan *source* dan *header*) agar kode lebih rapi, terstruktur, dan mudah dimaintain.

---

## 🎮 Fitur Utama
* **Arsitektur Modular:** Pemisahan komponen kode yang rapi ke dalam folder `src/` dan `include/` untuk memisahkan logika data dengan utilitas.
* **Render Halus (No Flicker):** Menggunakan manipulasi posisi kursor konsol (`SetConsoleCursorPosition`) alih-alih `system("cls")` di dalam loop game untuk menghindari efek layar berkedip.
* **Sistem Skor & High Score:** Pencatatan skor real-time serta penyimpanan rekor skor tertinggi (*High Score*) sepanjang sesi aplikasi aktif.
* **Kontrol Responsif:** Mendukung dua skema kontrol keyboard yang familier (*WASD* dan *Arrow Keys*).

---

## 📁 Struktur Proyek
Proyek ini diorganisasikan dengan memisahkan file deklarasi (*Header*) dan file implementasi (*Source Code*) sebagai berikut:

```text
SnakeGame/
├── include/
│   ├── Common.h          # Konstanta arena, enum arah, dan deklarasi variabel global
│   ├── ConsoleUtils.h    # Deklarasi utilitas manipulasi tampilan konsol (warna & kursor)
│   └── SnakeGame.h       # Deklarasi fungsi logika gameplay dan layar menu
└── src/
    ├── Common.cpp        # Alokasi memori nyata untuk variabel global
    ├── ConsoleUtils.cpp  # Implementasi fungsi visual konsol Windows
    ├── SnakeGame.cpp     # Implementasi logika mekanik game (input, update, render)
    └── main.cpp          # Titik masuk utama program (Entry Point)
