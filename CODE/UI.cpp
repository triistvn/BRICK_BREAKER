#include <ncurses/curses.h>
#include "head/UI.h"

void UI::init() const {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(BRICK_MERAH,   COLOR_BLACK,     COLOR_RED);
        init_pair(BRICK_KUNING,  COLOR_BLACK,     COLOR_YELLOW);
        init_pair(BRICK_HIJAU,   COLOR_BLACK,     COLOR_GREEN);
        init_pair(BRICK_CYAN,    COLOR_BLACK,     COLOR_CYAN);
        init_pair(BRICK_BIRU,    COLOR_BLACK,     COLOR_BLUE);
        init_pair(BRICK_MAGENTA, COLOR_BLACK,     COLOR_MAGENTA);
        init_pair(BRICK_PUTIH,   COLOR_WHITE,   -1);
        init_pair(TEKS_MERAH,    COLOR_RED,     -1);
        init_pair(TEKS_KUNING,   COLOR_YELLOW,  -1);
        init_pair(TEKS_HIJAU,    COLOR_GREEN,   -1);
        init_pair(TEKS_CYAN,     COLOR_CYAN,    -1);
        init_pair(TEKS_BIRU,     COLOR_BLUE,    -1);
        init_pair(TEKS_MAGENTA,  COLOR_MAGENTA, -1);
        init_pair(TEKS_PUTIH,    COLOR_WHITE,   -1);
    }

    siapkanModeMenu();
}

void UI::selesai() const {
    curs_set(1);
    endwin();
}

void UI::siapkanModeMenu() const {
    timeout(-1);                    
}

void UI::siapkanModeGame() const {
    timeout(0);                     
}

bool UI::cekUkuranTerminal() const {
    int tinggiTerminal = 0, lebarTerminal = 0;
    getmaxyx(stdscr, tinggiTerminal, lebarTerminal);

    if (tinggiTerminal < TINGGI_LAYAR || lebarTerminal < LEBAR_LAYAR) {
        siapkanModeMenu();
        erase();
        mvprintw(1, 2, "Ukuran terminal terlalu kecil!");
        mvprintw(2, 2, "Minimal: %d kolom x %d baris", LEBAR_LAYAR, TINGGI_LAYAR);
        mvprintw(3, 2, "Saat ini: %d kolom x %d baris", lebarTerminal, tinggiTerminal);
        mvprintw(5, 2, "Perbesar jendela terminal lalu tekan tombol apa saja...");
        refresh();
        getch();
        return false;
    }
    return true;
}

void UI::tampilkanBingkai(int kiriX, int atasY, int lebarBingkai, int tinggiBingkai) const {
    int kananX = kiriX + lebarBingkai - 1;
    int bawahY = atasY + tinggiBingkai - 1;

    // Menampilkan 4 sudut
    mvaddch(atasY,  kiriX,  ACS_ULCORNER);
    mvaddch(atasY,  kananX, ACS_URCORNER);
    mvaddch(bawahY, kiriX,  ACS_LLCORNER);
    mvaddch(bawahY, kananX, ACS_LRCORNER);

    // Menampilkan Garis horizontal atas & bawah
    for (int i = 1; i < lebarBingkai - 1; ++i) {
        mvaddch(atasY,  kiriX + i, ACS_HLINE);
        mvaddch(bawahY, kiriX + i, ACS_HLINE);
    }

    // Menampilkan Garis vertikal kiri & kanan
    for (int j = 1; j < tinggiBingkai - 1; ++j) {
        mvaddch(atasY + j, kiriX,  ACS_VLINE);
        mvaddch(atasY + j, kananX, ACS_VLINE);
    }
}

// Menampilkan Lurus Horizontal dari kiri ke kanan, di baris tertentu
void UI::tampilkanGarisPemisah(int barisY) const {
    mvaddch(barisY, 0, ACS_LTEE);
    for (int kolomX = 1; kolomX < LEBAR_LAYAR - 1; ++kolomX) {
        mvaddch(barisY, kolomX, ACS_HLINE);
    }
    mvaddch(barisY, LEBAR_LAYAR - 1, ACS_RTEE);
}

// Menampilkan HUD (Score, Lives, Level) di atas arena
void UI::tampilkanHUD(int skor, int nyawa, int level, int totalLevel) const {
    attron(COLOR_PAIR(TEKS_PUTIH) | A_BOLD);
    mvprintw(2, 4,  "SCORE:%05d", skor);
    mvprintw(2, 26, "LIVES:%d", nyawa);
    mvprintw(2, 46, "LVL:%d/%d", level, totalLevel);
    attroff(COLOR_PAIR(TEKS_PUTIH) | A_BOLD);

    tampilkanGarisPemisah(4);
}

// Menampilkan susunan brick di arena
void UI::tampilkanSusunanBrick(const int susunanBrick[BARIS_BRICK][KOLOM_BRICK]) const {
    for (int baris = 0; baris < BARIS_BRICK; ++baris) {
        for (int kolom = 0; kolom < KOLOM_BRICK; ++kolom) {
            int warnaBrick = susunanBrick[baris][kolom];
            if (warnaBrick <= 0) continue;

            int layarX = SUSUNAN_MULAI_X + kolom * LEBAR_BRICK;
            int layarY = SUSUNAN_MULAI_Y + baris;

            attron(COLOR_PAIR(warnaBrick) | A_BOLD);
            mvprintw(layarY, layarX, "[==]");
            attroff(COLOR_PAIR(warnaBrick) | A_BOLD);
        }
    }
}

// Menampilkan arena permainan: bingkai, HUD, dan susunan brick
void UI::tampilkanArenaPermainan(int skor, int nyawa, int level, int totalLevel,
                           const int susunanBrick[BARIS_BRICK][KOLOM_BRICK]) const {
    tampilkanBingkai(0, 0, LEBAR_LAYAR, TINGGI_LAYAR);
    tampilkanHUD(skor, nyawa, level, totalLevel);   
    tampilkanSusunanBrick(susunanBrick);
}

// Menampilkan UI Menu Utama
PilihanMenuUtama UI::tampilkanMenuUtama() const {
    siapkanModeMenu();

    const char* daftarMenu[] = {
        "NEW GAME",
        "GUIDEBOOK",
        "EXIT"
    };
    const int jumlahMenu = 3;
    int menuTerpilih = 1;

    while (true) {
        erase();
        tampilkanBingkai(0, 0, LEBAR_LAYAR, TINGGI_LAYAR);

        // Judul "CORTIS"
        attron(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
        mvprintw(4, 10, " #####   ####  #####  ######  ##  ##### ");
        mvprintw(5, 10, "##      ##  ## ##  ##   ##    ## ##     ");
        mvprintw(6, 10, "##      ##  ## #####    ##    ##  ####  ");
        mvprintw(7, 10, "##      ##  ## ##  ##   ##    ##     ## ");
        mvprintw(8, 10, " #####   ####  ##  ##   ##    ## #####  ");
        attroff(COLOR_PAIR(TEKS_KUNING) | A_BOLD);

        attron(COLOR_PAIR(TEKS_CYAN) | A_BOLD);
        mvprintw(10, 21, "[ BRICK BREAKER ]");
        attroff(COLOR_PAIR(TEKS_CYAN) | A_BOLD);

        tampilkanBingkai(18, 13, 21, 9);

        // Daftar menu
        for (int i = 1; i <= jumlahMenu; ++i) {
            int barisY = 15 + (i - 1) * 2;
            if (i == menuTerpilih) {
                attron(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
                mvprintw(barisY, 21, ">  %-12s", daftarMenu[i - 1]);
                attroff(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
            } else {
                attron(COLOR_PAIR(TEKS_PUTIH) | A_BOLD);
                mvprintw(barisY, 24, "%-12s", daftarMenu[i - 1]);
                attroff(COLOR_PAIR(TEKS_PUTIH) | A_BOLD);
            }
        }

        attron(A_DIM);
        mvprintw(27, 9, "[ATAS/BAWAH] Pilih Menu   [ENTER] Konfirmasi");
        attroff(A_DIM);

        refresh();

        int tombol = getch();
        if (tombol == KEY_UP || tombol == 'w' || tombol == 'W') {
            --menuTerpilih;
            if (menuTerpilih < 1) menuTerpilih = jumlahMenu;
        } else if (tombol == KEY_DOWN || tombol == 's' || tombol == 'S') {
            ++menuTerpilih;
            if (menuTerpilih > jumlahMenu) menuTerpilih = 1;
        } else if (tombol == KEY_ENTER || tombol == '\n' || tombol == '\r') {
            return static_cast<PilihanMenuUtama>(menuTerpilih);
        }
    }
}

// Menampilkan UI Guidebook
void UI::tampilkanGuidebook() const {
    siapkanModeMenu();

    erase();
    tampilkanBingkai(0, 0, LEBAR_LAYAR, TINGGI_LAYAR);

    attron(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
    mvprintw(3, 22, "GUIDEBOOK CORTIS");
    attroff(COLOR_PAIR(TEKS_KUNING) | A_BOLD);

    tampilkanGarisPemisah(5);

    // Kontrol
    attron(COLOR_PAIR(TEKS_CYAN) | A_BOLD);
    mvprintw(7, 4, "KONTROL:");
    attroff(COLOR_PAIR(TEKS_CYAN) | A_BOLD);
    mvprintw(8, 6, "A / D atau Panah Kiri / Kanan : Gerak Paddle");
    mvprintw(9, 6, "SPASI                         : Lepas Bola");
    // TODO nanti: tombol P untuk pause

    // Brick
    attron(COLOR_PAIR(TEKS_CYAN) | A_BOLD);
    mvprintw(12, 4, "BRICK:");
    attroff(COLOR_PAIR(TEKS_CYAN) | A_BOLD);

    for (int i = 0; i < JUMLAH_WARNA_BRICK; ++i) {
        attron(COLOR_PAIR(TEKS_MERAH + i) | A_BOLD);
        mvprintw(13, 6 + i * 5, "[==]");
        attroff(COLOR_PAIR(TEKS_MERAH + i) | A_BOLD);
    }
    mvprintw(14, 6, "Semua brick hancur dalam 1x hit (+%d poin)", POIN_PER_BRICK);
    mvprintw(15, 6, "Warna brick diacak setiap permainan baru");

    // Progres
    attron(COLOR_PAIR(TEKS_CYAN) | A_BOLD);
    mvprintw(17, 4, "PROGRES:");
    attroff(COLOR_PAIR(TEKS_CYAN) | A_BOLD);
    mvprintw(18, 6, "Selesaikan %d level berurutan untuk menang!", JUMLAH_LEVEL);

    attron(A_DIM);
    mvprintw(26, 11, "Tekan tombol apa saja untuk kembali...");
    attroff(A_DIM);

    refresh();
    getch();
}

// Menampilkan UI Menu Difficulty
PilihanDifficulty UI::tampilkanMenuDifficulty() const {
    siapkanModeMenu();

    const char* daftarMenu[] = {
        "EASY",
        "NORMAL",
        "HARD"
    };

    const int jumlahMenu = 3;
    int menuTerpilih = 1;

    while (true) {
        erase();
        tampilkanBingkai(0, 0, LEBAR_LAYAR, TINGGI_LAYAR);

        attron(COLOR_PAIR(TEKS_CYAN) | A_BOLD);
        mvprintw(3, 12, "PILIH DIFFICULTY / TINGKAT KESULITAN");
        attroff(COLOR_PAIR(TEKS_CYAN) | A_BOLD);

        // Daftar menu
        for (int i = 1; i <= jumlahMenu; ++i) {
            int barisY = 10 + (i - 1) * 2;
            if (i == menuTerpilih) {
                attron(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
                mvprintw(barisY, 24, ">  %-12s", daftarMenu[i - 1]);
                attroff(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
            } else {
                attron(COLOR_PAIR(TEKS_PUTIH) | A_BOLD);
                mvprintw(barisY, 27, "%-12s", daftarMenu[i - 1]);
                attroff(COLOR_PAIR(TEKS_PUTIH) | A_BOLD);
            }
        }

        attron(A_DIM);
        mvprintw(26, 9, "[ATAS/BAWAH] Pilih Menu   [ENTER] Konfirmasi");
        attroff(A_DIM);

        refresh();

        int tombol = getch();
        if (tombol == KEY_UP || tombol == 'w' || tombol == 'W') {
            --menuTerpilih;
            if (menuTerpilih < 1) menuTerpilih = jumlahMenu;
        } else if (tombol == KEY_DOWN || tombol == 's' || tombol == 'S') {
            ++menuTerpilih;
            if (menuTerpilih > jumlahMenu) menuTerpilih = 1;
        } else if (tombol == KEY_ENTER || tombol == '\n' || tombol == '\r') {
            return static_cast<PilihanDifficulty>(menuTerpilih);
        }
    }
}

// Menampilkan UI Layar Transisi Level
PilihanTransisiLevel UI::tampilkanLayarTransisiLevel() const {
    siapkanModeMenu();

    const char* daftarMenu[] = {
        "NEXT LEVEL",
        "RESTART LEVEL",
        "MAIN MENU"
    };
    const int jumlahMenu = 3;
    int menuTerpilih = 1;

    while (true) {
        erase();
        tampilkanBingkai(0, 0, LEBAR_LAYAR, TINGGI_LAYAR);

        attron(COLOR_PAIR(TEKS_CYAN) | A_BOLD);
        mvprintw(3, 24, "LEVEL COMPLETE!");
        attroff(COLOR_PAIR(TEKS_CYAN) | A_BOLD);

        // Daftar menu
        for (int i = 1; i <= jumlahMenu; ++i) {
            int barisY = 10 + (i - 1) * 2;
            if (i == menuTerpilih) {
                attron(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
                mvprintw(barisY, 24, ">  %-12s", daftarMenu[i - 1]);
                attroff(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
            } else {
                attron(COLOR_PAIR(TEKS_PUTIH) | A_BOLD);
                mvprintw(barisY, 27, "%-12s", daftarMenu[i - 1]);
                attroff(COLOR_PAIR(TEKS_PUTIH) | A_BOLD);
            }
        }

        attron(A_DIM);
        mvprintw(26, 9, "[ATAS/BAWAH] Pilih Menu   [ENTER] Konfirmasi");
        attroff(A_DIM);

        refresh();

        int tombol = getch();
        if (tombol == KEY_UP || tombol == 'w' || tombol == 'W') {
            --menuTerpilih;
            if (menuTerpilih < 1) menuTerpilih = jumlahMenu;
        } else if (tombol == KEY_DOWN || tombol == 's' || tombol == 'S') {
            ++menuTerpilih;
            if (menuTerpilih > jumlahMenu) menuTerpilih = 1;
        } else if (tombol == KEY_ENTER || tombol == '\n' || tombol == '\r') {
            return static_cast<PilihanTransisiLevel>(menuTerpilih);
        }
    }
}

// Menampilkan UI Game Over
PilihanAkhirGame UI::tampilkanGameOver(int skorAkhir, int levelTercapai) const {
    int menuTerpilih = 1;
    const int xJudul = (LEBAR_LAYAR - 23) / 2;

    siapkanModeMenu();

    while (true) {
        erase();
        tampilkanBingkai(0, 0, LEBAR_LAYAR, TINGGI_LAYAR);

        attron(COLOR_PAIR(TEKS_MERAH) | A_BOLD);
        mvprintw(2,  xJudul, "#####  ###  #   # #####");
        mvprintw(3,  xJudul, "#     #   # ## ## #    ");
        mvprintw(4,  xJudul, "# ### ##### # # # #### ");
        mvprintw(5,  xJudul, "#   # #   # #   # #    ");
        mvprintw(6,  xJudul, "##### #   # #   # #####");

        mvprintw(8,  xJudul, " ###  #   # ##### #### ");
        mvprintw(9,  xJudul, "#   # #   # #     #   #");
        mvprintw(10, xJudul, "#   # #   # ####  #### ");
        mvprintw(11, xJudul, "#   #  # #  #     #  # ");
        mvprintw(12, xJudul, " ###    #   ##### #   #");
        attroff(COLOR_PAIR(TEKS_MERAH) | A_BOLD);

        mvprintw(15, 19, "Level Tercapai : %d / %d", levelTercapai, JUMLAH_LEVEL);
        mvprintw(17, 19, "Skor Akhir     : %d", skorAkhir);

        if (menuTerpilih == TRY_AGAIN) {
            attron(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
            mvprintw(20, 21, ">> TRY AGAIN <<");
            attroff(COLOR_PAIR(TEKS_KUNING) | A_BOLD);

            attron(COLOR_PAIR(TEKS_PUTIH) | A_BOLD);
            mvprintw(22, 21, "   MENU UTAMA");
            attroff(COLOR_PAIR(TEKS_PUTIH) | A_BOLD);
        } else {
            attron(COLOR_PAIR(TEKS_PUTIH) | A_BOLD);
            mvprintw(20, 21, "   TRY AGAIN");
            attroff(COLOR_PAIR(TEKS_PUTIH) | A_BOLD);

            attron(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
            mvprintw(22, 21, ">> MAIN MENU <<");
            attroff(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
        }

        attron(A_DIM);
        mvprintw(26, 11, "[W/S / Panah] Pilih   [ENTER] Konfirmasi");
        attroff(A_DIM);

        refresh();

        int tombol = getch();
        if (tombol == KEY_UP || tombol == 'w' || tombol == 'W' ||
            tombol == KEY_DOWN || tombol == 's' || tombol == 'S') {
            menuTerpilih = 3 - menuTerpilih;
        } else if (tombol == KEY_ENTER || tombol == '\n' || tombol == '\r') {
            return static_cast<PilihanAkhirGame>(menuTerpilih);
        }
    }
}

// Menampilkan UI Victory
PilihanAkhirGame UI::tampilkanVictory(int skorAkhir) const {
    const int xJudul = (LEBAR_LAYAR - 41) / 2;

    siapkanModeMenu();

    while (true) {
        erase();
        tampilkanBingkai(0, 0, LEBAR_LAYAR, TINGGI_LAYAR);

        attron(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
        mvprintw(4, xJudul, "#   # #####  ###  #####  ###  ####  #   #");
        mvprintw(5, xJudul, "#   #   #   #       $   #   # #   #  # # ");
        mvprintw(6, xJudul, "#   #   #   #       #   #   # ####    #  ");
        mvprintw(7, xJudul, " # #    #   #       #   #   # #  #    #  ");
        mvprintw(8, xJudul, "  #   #####  ###    $    ###  #   #   #  ");
        attroff(COLOR_PAIR(TEKS_KUNING) | A_BOLD);

        mvprintw(11, 19, "Status     : %d / %d CLEAR!", JUMLAH_LEVEL, JUMLAH_LEVEL);
        mvprintw(13, 19, "Skor Akhir : %d", skorAkhir);

        attron(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
        mvprintw(19, 21, ">> MAIN MENU <<");
        attroff(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
        
        attron(A_DIM);
        mvprintw(26, 11, "[W/S / Panah] Pilih   [ENTER] Konfirmasi");
        attroff(A_DIM);

        refresh();

        int tombol = getch();
        if (tombol == KEY_ENTER || tombol == '\n' || tombol == '\r') {
            return static_cast<PilihanAkhirGame>(2);
        }
    }
}
