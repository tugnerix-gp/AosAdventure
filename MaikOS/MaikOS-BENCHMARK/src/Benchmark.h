#ifndef BENCHMARK_H_
#define BENCHMARK_H_

typedef unsigned long blong_t;
typedef unsigned int bint_t;

class Benchmark
{
private:

public:
    void addCommands();
    unsigned long prime_int (bint_t p, bint_t *count, Print *ps);
    unsigned long prime_long (blong_t p, blong_t *count, Print *ps);
    unsigned long mandelbrot_float(
        const float xmin,
        const float xmax,
        const float ymin,
        const int xres,
        const int yres,
        const char* filename
        );
    unsigned long mandelbrot_double(
        const double xmin,
        const double xmax,
        const double ymin,
        const int xres,
        const int yres,
        const char* filename
        );
};

extern Benchmark benchmark;

#endif
