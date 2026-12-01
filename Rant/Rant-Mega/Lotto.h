#ifndef LOTTO_H_
#define LOTTO_H_

#define LOTTO_TIPP_SIZE 6
#define LOTTO_SET_SIZE 45

class Lotto
{
private:
    uint8_t kugelmenge [LOTTO_SET_SIZE];
public:
    uint8_t tipp [LOTTO_TIPP_SIZE];
    Lotto();
    ~Lotto();
};

#endif
