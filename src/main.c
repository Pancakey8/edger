#include "ppm_img.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  if (argc < 3)
    return 1;
  size_t width, height;
  ppm_color_t *buf;
  int buf_size = ppm_load(argv[1], &width, &height, &buf);
  if (buf_size < 0) {
    switch (buf_size) {
    case PPM_LE_READ_FILE:
      fprintf(stderr, "Cannot open file '%s'\n", argv[1]);
      return 1;
    case PPM_LE_INVALID:
      fprintf(stderr, "Expected a valid P6 PPM file.\n");
      return 1;
    }
  }

  int sobelx[3][3] = {
      {-1, 0, 1},
      {-2, 0, 2},
      {-3, 0, 3},
  };

  int sobely[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

  // The loops can be merged, and there are unnecessary copies, but:
  // 1) Having 3 loops seems to help with auto-SIMD optimizations.
  // 2) 99% of the runtime seems to be reading/writing files. (1.2 -> 0.07s
  // after bulking read/write)
  for (size_t y = 0; y < height; ++y) {
    for (size_t x = 0; x < width; ++x) {
      // Grayscale
      ppm_color_t *color = &buf[y * width + x];
      color->r = color->g = color->b = 0.3 * color->r + 0.59 * color->g +
                                       0.11 * color->b; // Magic luminance?
    }
  }

  int16_t min = INT16_MAX, max = INT16_MIN;
  int16_t *mags = malloc(width * height * sizeof(int16_t));

  for (size_t y = 1; y < height - 1; ++y) {
    for (size_t x = 1; x < width - 1; ++x) {
      int sx = 0, sy = 0;
      for (size_t i = 0; i < 3; ++i) { // Convolution
        for (size_t j = 0; j < 3; ++j) {
          uint8_t gray = buf[(y + i - 1) * width + (x + j - 1)].r;
          sx += sobelx[i][j] * gray;
          sy += sobely[i][j] * gray;
        }
      }
      int16_t mag = abs(sx) + abs(sy);
      if (mag > max)
        max = mag;
      if (mag < min)
        min = mag;
      mags[y * width + x] = mag;
    }
  }

  ppm_color_t *out = malloc(width * height * sizeof(ppm_color_t));
  float scaling = 255.0f / (max - min);
  for (size_t y = 1; y < height - 1; ++y) {
    for (size_t x = 1; x < width - 1; ++x) {
      int16_t mag = mags[y * width + x];
      ppm_color_t *clr = &out[y * width + x];
      clr->r = clr->g = clr->b = scaling * (mag - min);
    }
  }

  int status = ppm_save(argv[2], out, width, height);
  if (status < 0) {
    switch (status) {
    case PPM_SE_PERM:
      fprintf(stderr, "Cannot write to file '%s'\n", argv[2]);
      free(buf);
      free(out);
      return 1;
    }
  }

  free(buf);
  free(out);
  return 0;
}