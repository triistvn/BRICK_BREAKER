#include <ncurses/curses.h>
#include <cstdlib>
#include <ctime>
#include "head/UI.h"
#include "head/game.h"

static void mainkanSesi(const UI& ui, Game& game) {
    game.mulaiGameBaru();

    while (true) {
        HasilGame hasil = game.jalankanPermainan();

        if (hasil == HASIL_KELUAR) 
        return;                 

        if (hasil == HASIL_LEVEL_SELESAI) {
            PilihanTransisiLevel pilihan = ui.tampilkanLayarTransisiLevel();
            if (pilihan == NEXT_LEVEL)         
             game.lanjutKeLevelBerikutnya();
            else if (pilihan == RESTART_LEVEL)
             game.ulangiLevel();
            else                              
             return;    
            continue;
        }

        PilihanAkhirGame akhir = (hasil == HASIL_SEMUA_SELESAI)
            ? ui.tampilkanVictory(game.ambilSkor())
            : ui.tampilkanGameOver(game.ambilSkor(), game.ambilLevel());

        if (akhir == TRY_AGAIN) { game.mulaiGameBaru(); continue; }
        return;                                           
    }
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));  

    UI ui;
    ui.init();
    if (!ui.cekUkuranTerminal()) {
        ui.selesai();
        return 1;
    }

    Game game(ui);

    bool berjalan = true;
    while (berjalan) {
        switch (ui.tampilkanMenuUtama()) {
            case NEW_GAME:
                game.aturDifficulty(ui.tampilkanMenuDifficulty());
                mainkanSesi(ui, game);
                break;
            case GUIDEBOOK:
                ui.tampilkanGuidebook();
                break;
            case EXIT:
                berjalan = false;
                break;
        }
    }

    ui.selesai();
    return 0;
}
