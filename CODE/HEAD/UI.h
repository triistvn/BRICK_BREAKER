#ifndef UI_H
#define UI_H

// konstanta Ukuran Layar Game
const int LEBAR_LAYAR   = 60;
const int TINGGI_LAYAR  = 30;

// konstanta Brick
const int JUMLAH_LEVEL  = 2;    
const int BARIS_BRICK   = 7;
const int KOLOM_BRICK   = 14;
const int LEBAR_BRICK   = 4;     
const int SUSUNAN_MULAI_X   = 2;
const int SUSUNAN_MULAI_Y   = 6;
const int JUMLAH_WARNA_BRICK = 6; 
const int POIN_PER_BRICK     = 10;

// Konstanta Batas Arena Permainan (Agar Bola Tidak Keluar Arena)
const int BATAS_ATAS_ARENA  = 5;
const int BATAS_BAWAH_ARENA = 28;
const int BATAS_KIRI_ARENA  = 1;
const int BATAS_KANAN_ARENA = LEBAR_LAYAR - 2;
 
// Warna untuk ncurses (COLOR_PAIR)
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

// Pilihan Menu
enum PilihanMenuUtama {
    NEW_GAME = 1,
    GUIDEBOOK,
    EXIT
};

// Pilihan Untuk UI Game Over / Victory
enum PilihanAkhirGame {
    TRY_AGAIN = 1,
    AKHIR_MAIN_MENU,
};

// Pilihan Untuk UI Difficulty
enum PilihanDifficulty {
    EASY = 1,
    NORMAL,
    HARD
};

// Pilihan Untuk UI Transisi Level
enum PilihanTransisiLevel {
    NEXT_LEVEL = 1,
    RESTART_LEVEL,
    MAIN_MENU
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

    void tampilkanArenaPermainan(int skor, int nyawa, int level, int totalLevel,
                     const int susunanBrick[BARIS_BRICK][KOLOM_BRICK]) const;
    
    void tampilkanBingkai(int kiriX, int atasY, int lebarBingkai, int tinggiBingkai) const;

    PilihanMenuUtama tampilkanMenuUtama() const;
    void             tampilkanGuidebook() const;
    PilihanAkhirGame tampilkanGameOver(int skorAkhir, int levelTercapai) const;
    PilihanAkhirGame tampilkanVictory(int skorAkhir) const;
    PilihanDifficulty tampilkanMenuDifficulty() const;
    PilihanTransisiLevel tampilkanLayarTransisiLevel() const;

private:
    void tampilkanGarisPemisah(int barisY) const;
    void tampilkanHUD(int skor, int nyawa, int level, int totalLevel) const;
    void tampilkanSusunanBrick(const int susunanBrick[BARIS_BRICK][KOLOM_BRICK]) const;
};

#endif
