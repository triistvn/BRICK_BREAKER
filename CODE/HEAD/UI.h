#ifndef UI_H
#define UI_H

// Ukuran layar
const int LEBAR_LAYAR   = 60;
const int TINGGI_LAYAR  = 30;

// Level & map brick
const int JUMLAH_LEVEL  = 3;     // harus sama dengan jumlah blok level di level.h
const int BARIS_MAP     = 7;
const int KOLOM_MAP     = 14;
const int LEBAR_BRICK   = 4;     // "[==]" = 4 karakter
const int MAP_START_X   = 2;
const int MAP_START_Y   = 6;

// Paddle
const int PADDLE_Y      = 25;
const int LEBAR_PADDLE  = 9;

// Batas area main bola (di dalam bingkai, di bawah garis pemisah HUD)
const int BATAS_ATAS_Y  = 5;
const int BATAS_BAWAH_Y = 28;
const int BATAS_KIRI_X  = 1;
const int BATAS_KANAN_X = LEBAR_LAYAR - 2;

// Aturan permainan
const int NYAWA_AWAL         = 5;
const int POIN_PER_BRICK     = 10;
const int JUMLAH_WARNA_BRICK = 6;    
const int WAKTU_FRAME_MS     = 50;   


enum WarnaPair {
    BRICK_MERAH = 1,
    BRICK_KUNING,
    BRICK_HIJAU,
    BRICK_CYAN,
    BRICK_BIRU,
    BRICK_MAGENTA,
    BRICK_PUTIH,
    TEKS_MERAH,
    TEKS_KUNING,
    TEKS_HIJAU,
    TEKS_CYAN,
    TEKS_BIRU,
    TEKS_MAGENTA,
    TEKS_PUTIH
};

enum PilihanMenuUtama {
    MENU_NEW_GAME = 0,
    MENU_GUIDEBOOK,
    MENU_EXIT
};

enum PilihanAkhirGame {
    AKHIR_MAIN_LAGI = 0,
    AKHIR_MENU_UTAMA
};

class UI {
public:
    UI() = default;

    // Mulai / akhiri ncurses
    void init() const;
    void selesai() const;
    bool cekUkuranTerminal() const;

    // Mode input: menu menunggu tombol, game tidak menunggu lama
    void siapkanModeMenu() const;
    void siapkanModeGame() const;

    void tampilkanArena(int skor, int nyawa, int level, int totalLevel,
                     const int peta[BARIS_MAP][KOLOM_MAP]) const;

    void tampilkanBingkai(int kiriX, int atasY, int lebarBingkai, int tinggiBingkai) const;

    PilihanMenuUtama tampilkanMenuUtama() const;
    void             tampilkanGuidebook() const;
    PilihanAkhirGame tampilkanGameOver(int skorAkhir, int levelTercapai) const;
    PilihanAkhirGame tampilkanVictory(int skorAkhir) const;

    // TODO nanti: tampilkanMenuDifficulty, tampilkanPauseMenu, tampilkanLayarNaikLevel

private:
    void tampilkanGarisPemisah(int barisY) const;
    void tampilkanHUD(int skor, int nyawa, int level, int totalLevel) const;
    void tampilkanMap(const int peta[BARIS_MAP][KOLOM_MAP]) const;
};

#endif