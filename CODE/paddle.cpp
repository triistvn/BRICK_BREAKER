#include <ncurses/curses.h>
#include "head/UI.h"
#include "head/paddle.h"

Paddle::Paddle() {
    posisiBarisPaddle = BARIS_PADDLE;
    lebarPaddle = LEBAR_PADDLE_NORMAL;   
    reset();
}

void Paddle::aturLebarAwal(int difficulty) {
    switch (difficulty) {
        case EASY:   lebarPaddle = LEBAR_PADDLE_EASY;   break;
        case HARD:   lebarPaddle = LEBAR_PADDLE_HARD;   break;
        default:     lebarPaddle = LEBAR_PADDLE_NORMAL; break;
    }
    reset();                             
}

int Paddle::batasKananPaddle() const {
    return LEBAR_LAYAR - 1 - lebarPaddle;
}

void Paddle::reset() {
    posisiKolomPaddle = (LEBAR_LAYAR - lebarPaddle) / 2;  
} 

void Paddle::gerakKiri() {
    posisiKolomPaddle -= 2;
    if (posisiKolomPaddle < BATAS_KIRI_ARENA) posisiKolomPaddle = BATAS_KIRI_ARENA;
}

void Paddle::gerakKanan() {
    posisiKolomPaddle += 2;
    if (posisiKolomPaddle > batasKananPaddle()) posisiKolomPaddle = batasKananPaddle();
}

void Paddle::tampilkan() const {
    attron(COLOR_PAIR(TEKS_CYAN) | A_BOLD);
    mvhline(posisiBarisPaddle, posisiKolomPaddle, '=', lebarPaddle);
    attroff(COLOR_PAIR(TEKS_CYAN) | A_BOLD);
}

int Paddle::ambilPosisiHorizontal() const { 
    return posisiKolomPaddle; }

int Paddle::ambilPosisiVertikal() const { 
    return posisiBarisPaddle; }

int Paddle::ambilLebar() const { 
    return lebarPaddle; }
