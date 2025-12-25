#pragma once
#include <stdint.h>

typedef struct {
    int width;
    int height;
    int channels;      // 3 or 4
    uint8_t *pixels;   // RGBA
} IcoImage;

typedef struct {
    int image_count;
    IcoImage *images;
} IcoFile;

/* decode */
int ico_load(const char *path, IcoFile *ico);

/* encode */
int ico_save(const char *path, const IcoFile *ico);

/* cleanup */
void ico_free(IcoFile *ico);
