#ifndef GAME_H
#define GAME_H

#include "UI.h"
#include "paddle.h"
#include "bola.h"

enum HasilGame {
    HASIL_LEVEL_SELESAI = 1,   
    HASIL_SEMUA_SELESAI,        
    HASIL_KALAH,                
    HASIL_KELUAR                
};

class Game {
private:
    const UI&         ui;          
    Paddle            paddle;
    Bola              bola;
    PilihanDifficulty difficulty;

    int susunanBrick[BARIS_BRICK][KOLOM_BRICK];   
    int skor;
    int skorAwalLevel; 
    int nyawa;
    int level;
    int sisaBrick;

    int  arahPaddle;               
    int  sisaTahan;                
    bool menahan;                  

    int  muatSusunan(int nomorLevel);               
    bool adaBrick(int layarX, int layarY) const;
    bool hancurkanBrick(int layarX, int layarY);   

    void mulaiLevel();
    void tekanArah(int arah);                       
    void perbaruiPaddle();                         
    bool prosesInput(int tombol);                   
    void perbaruiBola();
    bool tabrakBrick();                            
    void tampilkanSemua() const;

public:
    explicit Game(const UI& antarmuka);

    void aturDifficulty(PilihanDifficulty difficultyBaru);   
    void mulaiGameBaru();                 
    void ulangiLevel();                     
    void lanjutKeLevelBerikutnya();

    HasilGame jalankanPermainan();        
    int ambilSkor() const;
    int ambilLevel() const;
};

#endif
