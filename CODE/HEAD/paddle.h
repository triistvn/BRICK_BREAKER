#ifndef PADDLE_H
#define PADDLE_H

const int LEBAR_PADDLE_EASY   = 13;
const int LEBAR_PADDLE_NORMAL = 11;
const int LEBAR_PADDLE_HARD   = 9;
const int BARIS_PADDLE        = 27;  

class Paddle {
private:
    int posisiKolomPaddle;       
    int posisiBarisPaddle;       
    int lebarPaddle;    
    int batasKananPaddle() const;  

public:
    Paddle();

    void aturLebarAwal(int difficulty);   

    void reset();                        
    void gerakKiri();
    void gerakKanan();

    void tampilkan() const;

    int ambilPosisiHorizontal() const;
    int ambilPosisiVertikal() const;
    int ambilLebar() const;
};

#endif
