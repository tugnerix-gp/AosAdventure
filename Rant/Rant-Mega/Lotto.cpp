//#define DEBUG

#include <DebugPrint.h>
#include "Lotto.h"
#include "Rant.h"


Lotto::Lotto()
{
    for (unsigned int i = 0; i < sizeof(kugelmenge); ++i){
        kugelmenge[i] = i + 1;
    }
    for (unsigned int i = 0; i < sizeof(tipp); ++i){
        uint16_t rand = rant.gets_b();
        int s = sizeof(kugelmenge) - i;
        int j = rand%(s);
        tipp[i] = kugelmenge[j];
        if (j == (s-1)) continue; // letzte Kugel
        for (;j < s; ++j){
            kugelmenge[j] = kugelmenge[j+1];
        }
    }
}

Lotto::~Lotto()
{
}

