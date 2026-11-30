#include <ncurses/curses.h>
#include "head/game.h"
#include "head/level.h"

namespace {
    struct StatKesulitan {
        int nyawa;
        int jedaBola;    
    };

    StatKesulitan ambilStat(PilihanDifficulty difficulty) {
        switch (difficulty) {
            case EASY:   return { 5, JEDA_BOLA_PELAN  };
            case NORMAL: return { 4, JEDA_BOLA_NORMAL };
            default:     return { 3, JEDA_BOLA_CEPAT  };
        }
    }

    const int FRAME_TAHAN_PADDLE = 5;
    const int WAKTU_FRAME_MS     = 30;
    const int JEDA_AKHIR_LEVEL_MS = 500;  
}

Game::Game(const UI& antarmuka)
    : ui(antarmuka), difficulty(NORMAL),
      skor(0), skorAwalLevel(0), nyawa(0), level(1), sisaBrick(0),
      arahPaddle(0), sisaTahan(0), menahan(false) {
    mulaiGameBaru();
}

int Game::muatSusunan(int nomorLevel) {
    if (nomorLevel < 1)            nomorLevel = 1;
    if (nomorLevel > JUMLAH_LEVEL) nomorLevel = JUMLAH_LEVEL;

    int jumlahBrick = 0;
    for (int baris = 0; baris < BARIS_BRICK; ++baris) {
        for (int kolom = 0; kolom < KOLOM_BRICK; ++kolom) {
            susunanBrick[baris][kolom] = TEMPLATE_LEVEL[nomorLevel - 1][baris][kolom];
            if (susunanBrick[baris][kolom] > 0) ++jumlahBrick;
        }
    }
    return jumlahBrick;
}

bool Game::adaBrick(int layarX, int layarY) const {
    if (layarX < SUSUNAN_MULAI_X || layarY < SUSUNAN_MULAI_Y) return false;  

    int kolom = (layarX - SUSUNAN_MULAI_X) / LEBAR_BRICK;
    int baris = layarY - SUSUNAN_MULAI_Y;
    if (kolom >= KOLOM_BRICK || baris >= BARIS_BRICK) return false;

    return susunanBrick[baris][kolom] > 0;
}

bool Game::hancurkanBrick(int layarX, int layarY) {
    if (!adaBrick(layarX, layarY)) return false;

    int kolom = (layarX - SUSUNAN_MULAI_X) / LEBAR_BRICK;
    int baris = layarY - SUSUNAN_MULAI_Y;
    susunanBrick[baris][kolom] = 0;     
    skor += POIN_PER_BRICK;
    --sisaBrick;
    return true;
}

void Game::aturDifficulty(PilihanDifficulty difficultyBaru) {
    difficulty = difficultyBaru;
}

void Game::mulaiGameBaru() {
    StatKesulitan stat = ambilStat(difficulty);

    paddle.aturLebarAwal(static_cast<int>(difficulty));
    bola.aturJedaAwal(stat.jedaBola);
    nyawa = stat.nyawa;
    skor  = 0;
    level = 1;
    mulaiLevel();
}

void Game::mulaiLevel() {
    skorAwalLevel = skor;
    arahPaddle = 0; sisaTahan = 0; menahan = false;
    sisaBrick     = muatSusunan(level);
    paddle.reset();
    bola.reset(paddle);
}

void Game::ulangiLevel() {
    skor = skorAwalLevel;
    mulaiLevel();
}

void Game::lanjutKeLevelBerikutnya() {
    if (level < JUMLAH_LEVEL) ++level;
    mulaiLevel();
}

void Game::tekanArah(int arah) {
    if (arah == arahPaddle && sisaTahan > 0) {
        menahan = true;
    } else {
        menahan    = false;
        arahPaddle = arah;
        if (arah < 0) paddle.gerakKiri(); else paddle.gerakKanan();
    }
    sisaTahan = FRAME_TAHAN_PADDLE;
}

void Game::perbaruiPaddle() {
    if (sisaTahan <= 0) return;

    if (menahan) {
        if (arahPaddle < 0) paddle.gerakKiri(); else paddle.gerakKanan();
    }
    if (--sisaTahan == 0) {
        arahPaddle = 0;
        menahan    = false;
    }
}

bool Game::prosesInput(int tombol) {
    if (tombol == 'q' || tombol == 'Q') return true;

    if (tombol == 'a' || tombol == 'A' || tombol == KEY_LEFT) {
        tekanArah(-1);
    } else if (tombol == 'd' || tombol == 'D' || tombol == KEY_RIGHT) {
        tekanArah(+1);
    } else if (tombol == ' ') {
        bola.lepaskan();
    }
    return false;
}

bool Game::tabrakBrick() {
    int x  = bola.ambilPosisiKolomBola();
    int y  = bola.ambilPosisiBarisBola();
    int nx = x + bola.ambilArahHorizontal();
    int ny = y + bola.ambilArahVertikal();

    bool vertikal   = adaBrick(x, ny);
    bool horizontal = adaBrick(nx, y);
    bool diagonal   = adaBrick(nx, ny);
    if (!vertikal && !horizontal && !diagonal) return false;

    if (vertikal) {
        hancurkanBrick(x, ny);
        bola.pantulkanVertikal();
    }
    if (horizontal) {
        hancurkanBrick(nx, y);
        bola.pantulkanHorizontal();
    }
    if (!vertikal && !horizontal) {         
        hancurkanBrick(nx, ny);
        bola.pantulkanVertikal();
        bola.pantulkanHorizontal();
    }
    return true;
}

void Game::perbaruiBola() {
    if (bola.apakahMenempel()) {
        bola.ikutiPaddle(paddle);
        return;
    }
    if (!bola.waktunyaMelangkah()) return;

    for (int ulang = 0; ulang < 4; ++ulang) {
        bola.pantulkanDariBatas(paddle);
        if (!tabrakBrick()) break;
    }
    bola.pindah();

    if (bola.jatuhKeBawah()) {
        --nyawa;
        paddle.reset();
        bola.reset(paddle);
    }
}

void Game::tampilkanSemua() const {
    erase();
    ui.tampilkanArenaPermainan(skor, nyawa, level, JUMLAH_LEVEL, susunanBrick);
    paddle.tampilkan();
    bola.tampilkan();

    attron(A_DIM);
    mvprintw(3, 4, "[Q] KELUAR KE MENU");
    attroff(A_DIM);

    if (bola.apakahMenempel()) {
        attron(A_DIM);
        mvprintw(22, 13, "TEKAN SPASI UNTUK MELUNCURKAN BOLA");
        attroff(A_DIM);
    }
    refresh();
}

HasilGame Game::jalankanPermainan() {
    ui.siapkanModeGame();
    flushinp();                       

    while (true) {
        int tombol;
        while ((tombol = getch()) != ERR) {
            if (prosesInput(tombol)) {
                flushinp();
                return HASIL_KELUAR;       
            }
        }

        perbaruiPaddle();
        perbaruiBola();
        tampilkanSemua();

        HasilGame hasil;
        if (nyawa <= 0) {
            hasil = HASIL_KALAH;
        } else if (sisaBrick == 0) {
            hasil = (level < JUMLAH_LEVEL) ? HASIL_LEVEL_SELESAI : HASIL_SEMUA_SELESAI;
        } else {
            napms(WAKTU_FRAME_MS);
            continue;
        }

        napms(JEDA_AKHIR_LEVEL_MS);     
        flushinp();                    
        return hasil;
    }
}

int Game::ambilSkor() const {
    return skor;
}

int Game::ambilLevel() const {
    return level;
}
