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
