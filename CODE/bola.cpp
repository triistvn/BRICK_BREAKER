#include <ncurses/curses.h>
#include <cstdlib>
#include "head/UI.h"
#include "head/bola.h"

Bola::Bola() {
    posisiKolomBola       = LEBAR_LAYAR / 2;
    posisiBarisBola       = BARIS_PADDLE - 1;
    arahHorizontalBola    = 1;
    arahVertikalBola      = -1;
    menempel              = true;
    jedaGerakBola         = JEDA_BOLA_NORMAL;   
    hitunganFrame         = 0;
}

// Bola diam tepat di atas tengah paddle
void Bola::ikutiPaddle(const Paddle& paddle) {
    posisiKolomBola = paddle.ambilPosisiHorizontal() + paddle.ambilLebar() / 2;
    posisiBarisBola = paddle.ambilPosisiVertikal() - 1;
}

void Bola::reset(const Paddle& paddle) {
    menempel              = true;
    arahHorizontalBola    = 1;
    arahVertikalBola      = -1;
    hitunganFrame         = 0;
    ikutiPaddle(paddle);
}

void Bola::lepaskan() {
    if (!menempel) return;

    menempel            = false;
    arahVertikalBola    = -1;                          
    arahHorizontalBola  = (rand() % 2 == 0) ? -1 : 1;  
}

void Bola::aturJedaAwal(int jeda) {
    jedaGerakBola = (jeda < 1) ? 1 : jeda;
}

bool Bola::waktunyaMelangkah() {
    if (menempel) return false;

    ++hitunganFrame;
    if (hitunganFrame < jedaGerakBola) return false;  
    hitunganFrame = 0;
    return true;
}

void Bola::pantulkanDariBatas(const Paddle& paddle) {
    int berikutnyaX = posisiKolomBola + arahHorizontalBola;
    int berikutnyaY = posisiBarisBola + arahVertikalBola;

    if (berikutnyaX < BATAS_KIRI_ARENA || berikutnyaX > BATAS_KANAN_ARENA) {
        arahHorizontalBola = -arahHorizontalBola;
    }

    if (berikutnyaY < BATAS_ATAS_ARENA) {
        arahVertikalBola = -arahVertikalBola;
    }

    berikutnyaX = posisiKolomBola + arahHorizontalBola;
    berikutnyaY = posisiBarisBola + arahVertikalBola;
    if (arahVertikalBola > 0 && berikutnyaY == paddle.ambilPosisiVertikal()) {
        int bagianPaddle = berikutnyaX - paddle.ambilPosisiHorizontal();  
        if (bagianPaddle >= 0 && bagianPaddle < paddle.ambilLebar()) {
            arahVertikalBola = -1;
        }
    }
}

void Bola::pindah() {
    posisiKolomBola += arahHorizontalBola;
    posisiBarisBola += arahVertikalBola;
}

void Bola::pantulkanVertikal() {
    arahVertikalBola = -arahVertikalBola;
}

void Bola::pantulkanHorizontal() {
    arahHorizontalBola = -arahHorizontalBola;
}

bool Bola::apakahMenempel() const {
    return menempel;
}

bool Bola::jatuhKeBawah() const {
    return posisiBarisBola >= BATAS_BAWAH_ARENA;
}

void Bola::tampilkan() const {
    attron(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
    mvaddch(posisiBarisBola, posisiKolomBola, 'O');
    attroff(COLOR_PAIR(TEKS_KUNING) | A_BOLD);
}

int Bola::ambilPosisiKolomBola() const {
    return posisiKolomBola;
}

int Bola::ambilPosisiBarisBola() const {
    return posisiBarisBola;
}

int Bola::ambilArahHorizontal() const {
    return arahHorizontalBola;
}

int Bola::ambilArahVertikal() const {
    return arahVertikalBola;
}

#ifndef BOLA_H
#define BOLA_H

#include "paddle.h"

const int JEDA_BOLA_CEPAT  = 2;   
const int JEDA_BOLA_NORMAL = 3;
const int JEDA_BOLA_PELAN  = 4;

class Bola {
private:
    int  posisiKolomBola;
    int  posisiBarisBola;
    int  arahHorizontalBola;            
    int  arahVertikalBola;            
    bool menempel;         

    int  jedaGerakBola;    
    int  hitunganFrame;    

public:
    Bola();

    void reset(const Paddle& paddle);      
    void lepaskan();                        
    void ikutiPaddle(const Paddle& paddle); 

    bool waktunyaMelangkah();                    
    void pantulkanDariBatas(const Paddle& paddle);
    void pindah();                                 

    void aturJedaAwal(int jeda);           

    void pantulkanVertikal();              
    void pantulkanHorizontal();            

    bool apakahMenempel() const;
    bool jatuhKeBawah() const;            
    void tampilkan() const;

    int ambilPosisiKolomBola() const;
    int ambilPosisiBarisBola() const;
    int ambilArahHorizontal() const;
    int ambilArahVertikal() const;
};

#endif
