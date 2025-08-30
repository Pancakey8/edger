#include "ppm_img.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int ppm_load(const char *file_path, size_t *width, size_t *height,
             ppm_color_t **out) {
  FILE *fs = fopen(file_path, "rb");
  if (fs == NULL)
    return PPM_LE_READ_FILE;

  char format[3];
  if (fscanf(fs, "%2s", format) != 1 || strcmp(format, "P6") != 0) {
    fclose(fs);
    return PPM_LE_INVALID;
  }

  if (fscanf(fs, "%zu %zu", width, height) != 2) {
    fclose(fs);
    return PPM_LE_INVALID;
  }

  int maxval;
  if (fscanf(fs, "%d\n", &maxval) != 1 || maxval != 255) {
    fclose(fs);
    return PPM_LE_INVALID;
  }

  size_t s = *width * *height * sizeof(ppm_color_t);
  *out = malloc(s);
  fread(*out, sizeof(ppm_color_t), *width * *height, fs);
  fclose(fs);

  return s;
}

int ppm_save(const char *file_path, ppm_color_t *buf, size_t width,
             size_t height) {
  FILE *fs = fopen(file_path, "wb+");
  if (fs == NULL) {
    return PPM_SE_PERM;
  }
  fprintf(fs, "P6\n%zu %zu\n255\n", width, height);
  fwrite(buf, sizeof(ppm_color_t), width * height, fs);
  fflush(fs);
  fclose(fs);
  return 0;
}