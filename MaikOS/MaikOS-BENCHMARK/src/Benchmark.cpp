
#include <Arduino.h>
#include <SimpleSerialShell.h>
#include <MOS_SDCard.h>
#include <DebugPrint.h>
#include <MOS_Boards.h>
#include "Benchmark.h"

Benchmark benchmark;

static int prime_int_cmd (int argc, char** argv)
{
    bint_t p = 1000;
    bint_t count; 
    unsigned long time;
    Print *ps = NULL;
    if (argc >= 2){
        p = strtol(argv[1], 0, 10);
    }
    if (argc >= 3){
        if (argv[2][0] == 'p') ps = &shell;
    }
    shell.PRINT("sizeof(int) = ");
    shell.PRINT_VAR_LN(sizeof(bint_t));
    time = benchmark.prime_int(p, &count, ps);
    shell.PRINT_VAR(count);
    shell.PRINT(" prime numbers found in ");
    shell.PRINT_VAR(time);
    shell.PRINT(" ms\n");
    return 0;
}

static int prime_long_cmd (int argc, char** argv)
{
    blong_t p = 1000;
    blong_t count; 
    unsigned long time;
    Print *ps = NULL;
    if (argc >= 2){
        p = strtol(argv[1], 0, 10);
    }
    if (argc >= 3){
        if (argv[2][0] == 'p') ps = &shell;
    }
    shell.PRINT("sizeof(long) = ");
    shell.PRINT_VAR_LN(sizeof(blong_t));
    time = benchmark.prime_long(p, &count, ps);
    shell.PRINT_VAR(count);
    shell.PRINT(" prime numbers found in ");
    shell.PRINT_VAR(time);
    shell.PRINT(" ms\n");
    return 0;
}


#define NUM_PER_LINE 10

unsigned long Benchmark::prime_int (bint_t p, bint_t *count, Print *ps)
{
    bint_t i, j, k = 0, t = 0;
    bool found;
    unsigned long start, stop;
    *count = 0;
    start = millis();
    for (i = 2; i < p; ++i){
        found = true;
        for (j = 2; j < i; ++j){
            if (i % j == 0){
                found = false;
                break;
            }
            if (++t >= 1000){
                t = 0;
                MOS_WDT_RESET();
            }
        }
        if (found){
            (*count)++;
            if (ps != NULL){
                ps->PRINT_VAR(i);
                ps->PRINT(", ");
                if (++k >= NUM_PER_LINE){
                    ps->PRINT("\n");
                    k = 0;
                }
            }
        }
    }
    if (ps != NULL && k != 0){
        ps->PRINT("\n");
    }
    stop = millis();
    return stop - start;
}

unsigned long Benchmark::prime_long (blong_t p, blong_t *count, Print *ps)
{
    blong_t i, j, k = 0, t = 0;
    bool found;
    unsigned long start, stop;
    *count = 0;
    start = millis();
    for (i = 2; i < p; ++i){
        found = true;
        for (j = 2; j < i; ++j){
            if (i % j == 0){
                found = false;
                break;
            }
            if (++t >= 1000){
                t = 0;
                MOS_WDT_RESET();
            }
        }
        if (found){
            (*count)++;
            if (ps != NULL){
                ps->PRINT_VAR(i);
                ps->PRINT(", ");
                if (++k >= NUM_PER_LINE){
                    ps->PRINT("\n");
                    k = 0;
                }
            }
        }
    }
    if (ps != NULL && k != 0){
        ps->PRINT("\n");
    }
    stop = millis();
    return stop - start;
}


static int mandelbrot_float_cmd(int argc, char* argv[])
{
    int index = 0;
    int xres = 256;
    unsigned long time;
    /* Parse the command line arguments. */
    if (argc >= 3) {
        /* Image size, width is given, height is computed. */
        xres = atoi(argv[2]);
    }
    if (argc >= 2) {
        index = atoi(argv[1]);
    }
    switch (index)
    {
    case 1:
        time = benchmark.mandelbrot_float(0.27085, 0.27100, 0.004640, xres, xres,
                             "/benchmark/mbrot_f1.bmp");    
        break;
    default:
        time = benchmark.mandelbrot_float(-2.0, 2.0, -2.0, xres, xres,
                             "/benchmark/mbrot_f.bmp");    
        break;
    }
    shell.PRINT("Generated(float) mandelbrot in ");
    shell.PRINT_VAR(time);
    shell.PRINT(" ms\n");
    return 0;
}

static int mandelbrot_double_cmd(int argc, char* argv[])
{
    int index = 0;
    int xres = 256;
    unsigned long time;
    /* Parse the command line arguments. */
    if (argc >= 3) {
        /* Image size, width is given, height is computed. */
        xres = atoi(argv[2]);
    }
    if (argc >= 2) {
        index = atoi(argv[1]);
    }
    switch (index)
    {
    case 1:
        time = benchmark.mandelbrot_double(0.27085, 0.27100, 0.004640, xres, xres,
                             "/benchmark/mbrot_d1.bmp");    
        break;
    default:
        time = benchmark.mandelbrot_double(-2.0, 2.0, -2.0, xres, xres,
                             "/benchmark/mbrot_d.bmp");    
        break;
    }
    shell.PRINT("Generated(double) mandelbrot in ");
    shell.PRINT_VAR(time);
    shell.PRINT(" ms\n");
    return 0;
}


  
unsigned long Benchmark::mandelbrot_float(
    const float xmin,
    const float xmax,
    const float ymin,
    const int xres,
    const int yres,
    const char* filename
    )
{
  const float ymax = ymin + ((xmax - xmin) * yres) / xres;
  const int16_t maxiter = 255;
  unsigned long start, stop;

  /*print parameters*/
  DEBUGP("Mandelbrot:\nxmin = ");
  DEBUGP_VAR(xmin);
  DEBUGP("\nxmax = ");
  DEBUGP_VAR(xmax);
  DEBUGP("\nymin = ");
  DEBUGP_VAR(ymin);
  DEBUGP("\nymax = ");
  DEBUGP_VAR(ymax);
  DEBUGP("\nxres = ");
  DEBUGP_VAR(xres);
  DEBUGP("\nyres = ");
  DEBUGP_VAR_LN(yres);

  file_t file;

  // create file, overwrite existing file.
  // Leading "/" is importand! Otherwise open fails! 
  if (!file.open(filename, O_WRONLY | O_CREAT)) {
      DEBUGP_VAR(filename);
      DEBUGP_LN(" ... open failed");
      return 0;
  }

  start = millis();

  // write bmp header
  unsigned char bmp_header[14] = {0};
  unsigned char dip_header[40] = {0};
  
  bmp_header[0] = 'B';
  bmp_header[1] = 'M';

  uint32_t raw_size = xres * yres * 3;
  uint32_t full_size = sizeof(bmp_header) + sizeof(dip_header) + raw_size;

  bmp_header[2] = full_size & 0xFF;
  bmp_header[3] = (full_size >> 8) & 0xFF;
  bmp_header[4] = (full_size >> 16) & 0xFF;
  bmp_header[5] = (full_size >> 24) & 0xFF;
  bmp_header[10] = sizeof(bmp_header) + sizeof(dip_header);

  file.write(bmp_header, sizeof(bmp_header));

  dip_header[0] = sizeof(dip_header);
  uint32_t width = xres;
  dip_header[4] = width & 0xFF;
  dip_header[5] = (width >> 8) & 0xFF;
  dip_header[6] = (width >> 16) & 0xFF;
  dip_header[7] = (width >> 24) & 0xFF;
  uint32_t hight = yres;
  dip_header[8] = hight & 0xFF;
  dip_header[9] = (hight >> 8) & 0xFF;
  dip_header[10] = (hight >> 16) & 0xFF;
  dip_header[11] = (hight >> 24) & 0xFF;
  dip_header[12] = 1; // 1 bitplane
  dip_header[14] = 24; // 24 bits per pixel
  dip_header[20] = raw_size & 0xFF;
  dip_header[21] = (raw_size >> 8) & 0xFF;
  dip_header[22] = (raw_size >> 16) & 0xFF;
  dip_header[23] = (raw_size >> 24) & 0xFF;
  dip_header[24] = 0x13; // 72 DPI horizontal
  dip_header[25] = 0x0b; 
  dip_header[28] = 0x13; // 72 DPI vertical
  dip_header[29] = 0x0b; 

  file.write(dip_header, sizeof(dip_header));

  
  /* Precompute pixel width and height. */
  float dx=(xmax-xmin)/xres;
  float dy=(ymax-ymin)/yres;

  float x, y; /* Coordinates of the current point in the complex plane. */
  //float u, v; /* Coordinates of the iterated point. */
  int i,j; /* Pixel counters */
  int k; /* Iteration counter */
  for (j = 0; j < yres; j++) {
    y = ymax - j * dy;
    for(i = 0; i < xres; i++) {
      float u = 0.0;
      float v = 0.0;
      float u2 = u * u;
      float v2 = v*v;
      x = xmin + i * dx;
      /* iterate the point */
      for (k = 1; k < maxiter && (u2 + v2 < 4.0); k++) {
            v = 2 * u * v + y;
            u = u2 - v2 + x;
            u2 = u * u;
            v2 = v * v;
      };
      /* compute  pixel color and write it to file */
      if (k >= maxiter) {
          /* interior */
          const unsigned char black[] = {0, 0, 0};
          file.write (black, sizeof(black));
      }
      else {
        /* exterior */
        unsigned char color[3];
        color[0] = (k << 3)+63;
        color[1] = (k << 2)+31;
        color[2] = (k << 1);
        file.write(color, sizeof(color));
      };
      MOS_WDT_RESET();
    }
  }
  file.flush();
  file.close();
  stop = millis();
  return stop - start;
}


unsigned long Benchmark::mandelbrot_double(
    const double xmin,
    const double xmax,
    const double ymin,
    const int xres,
    const int yres,
    const char* filename
    )
{
  const double ymax = ymin + ((xmax - xmin) * yres) / xres;
  const int16_t maxiter = 255;
  unsigned long start, stop;

  /*print parameters*/
  DEBUGP("Mandelbrot:\nxmin = ");
  DEBUGP_VAR(xmin);
  DEBUGP("\nxmax = ");
  DEBUGP_VAR(xmax);
  DEBUGP("\nymin = ");
  DEBUGP_VAR(ymin);
  DEBUGP("\nymax = ");
  DEBUGP_VAR(ymax);
  DEBUGP("\nxres = ");
  DEBUGP_VAR(xres);
  DEBUGP("\nyres = ");
  DEBUGP_VAR_LN(yres);

  file_t file;

  // create file, overwrite existing file.
  // Leading "/" is importand! Otherwise open fails! 
  if (!file.open(filename, O_WRONLY | O_CREAT)) {
      DEBUGP_VAR(filename);
      DEBUGP_LN(" ... open failed");
      return 0;
  }

  start = millis();

  // write bmp header
  unsigned char bmp_header[14] = {0};
  unsigned char dip_header[40] = {0};
  
  bmp_header[0] = 'B';
  bmp_header[1] = 'M';

  uint32_t raw_size = xres * yres * 3;
  uint32_t full_size = sizeof(bmp_header) + sizeof(dip_header) + raw_size;

  bmp_header[2] = full_size & 0xFF;
  bmp_header[3] = (full_size >> 8) & 0xFF;
  bmp_header[4] = (full_size >> 16) & 0xFF;
  bmp_header[5] = (full_size >> 24) & 0xFF;
  bmp_header[10] = sizeof(bmp_header) + sizeof(dip_header);

  file.write(bmp_header, sizeof(bmp_header));

  dip_header[0] = sizeof(dip_header);
  uint32_t width = xres;
  dip_header[4] = width & 0xFF;
  dip_header[5] = (width >> 8) & 0xFF;
  dip_header[6] = (width >> 16) & 0xFF;
  dip_header[7] = (width >> 24) & 0xFF;
  uint32_t hight = yres;
  dip_header[8] = hight & 0xFF;
  dip_header[9] = (hight >> 8) & 0xFF;
  dip_header[10] = (hight >> 16) & 0xFF;
  dip_header[11] = (hight >> 24) & 0xFF;
  dip_header[12] = 1; // 1 bitplane
  dip_header[14] = 24; // 24 bits per pixel
  dip_header[20] = raw_size & 0xFF;
  dip_header[21] = (raw_size >> 8) & 0xFF;
  dip_header[22] = (raw_size >> 16) & 0xFF;
  dip_header[23] = (raw_size >> 24) & 0xFF;
  dip_header[24] = 0x13; // 72 DPI horizontal
  dip_header[25] = 0x0b; 
  dip_header[28] = 0x13; // 72 DPI vertical
  dip_header[29] = 0x0b; 

  file.write(dip_header, sizeof(dip_header));

  
  /* Precompute pixel width and height. */
  double dx=(xmax-xmin)/xres;
  double dy=(ymax-ymin)/yres;

  double x, y; /* Coordinates of the current point in the complex plane. */
  //double u, v; /* Coordinates of the iterated point. */
  int i,j; /* Pixel counters */
  int k; /* Iteration counter */
  for (j = 0; j < yres; j++) {
    y = ymax - j * dy;
    for(i = 0; i < xres; i++) {
      double u = 0.0;
      double v = 0.0;
      double u2 = u * u;
      double v2 = v*v;
      x = xmin + i * dx;
      /* iterate the point */
      for (k = 1; k < maxiter && (u2 + v2 < 4.0); k++) {
            v = 2 * u * v + y;
            u = u2 - v2 + x;
            u2 = u * u;
            v2 = v * v;
      };
      /* compute  pixel color and write it to file */
      if (k >= maxiter) {
          /* interior */
          const unsigned char black[] = {0, 0, 0};
          file.write (black, sizeof(black));
      }
      else {
        /* exterior */
        unsigned char color[3];
        color[0] = (k << 3)+63;
        color[1] = (k << 2)+31;
        color[2] = (k << 1);
        file.write(color, sizeof(color));
      };
      MOS_WDT_RESET();
    }
  }
  file.flush();
  file.close();
  stop = millis();
  return stop - start;
}


void Benchmark::addCommands()
{
    shell.addCommand(F("prime_i"),prime_int_cmd);
    shell.addCommand(F("prime_l"),prime_long_cmd);
    shell.addCommand(F("mbrot_f"),mandelbrot_float_cmd);
    shell.addCommand(F("mbrot_d"),mandelbrot_double_cmd);
}
