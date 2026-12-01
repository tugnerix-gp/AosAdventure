#ifndef MGRAFICS_H_
#define MGRAFICS_H_



class MGrafics
{
private:
public:
    static void lotto_kugel(int mx, int my, int color, uint8_t lotto_zahl, int z_color);
    static void clock_ring(float mx, float my, int radius, int color);
    static void clock_pointers(float mx, float my, int radius, int color,
                               int h, int m, int s);
    
};


#endif
