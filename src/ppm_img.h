#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct __attribute__((packed)) ppm_color {
  uint8_t r, g, b;
} ppm_color_t;

enum ppm_load_errors { PPM_LE_READ_FILE = -1, PPM_LE_INVALID = -2 };

int ppm_load(const char *file_path, size_t *width, size_t *height,
             ppm_color_t **out);

enum ppm_save_errors { PPM_SE_PERM = -1 };

int ppm_save(const char *file_path, ppm_color_t *buf, size_t width,
             size_t height);