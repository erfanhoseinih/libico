#include "ico_structs.h"
#include "ico.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>   
#include <string.h>  

static uint16_t rd16(const uint8_t *p) {
    return p[0] | (p[1] << 8);
}

static uint32_t rd32(const uint8_t *p) {
    return p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
}


static int decode_bmp_icon(
    const uint8_t *data, size_t size,
    IcoImage *img
) {
    if (size < sizeof(BMP_Info)) return -1;

    BMP_Info bih;
    memcpy(&bih, data, sizeof(bih));

    int width  = bih.width;
    int height = bih.height / 2;
    int bpp    = bih.bit_count;

    if (bpp != 24 && bpp != 32) return -1;

    int row_bytes = ((width * bpp + 31) / 32) * 4;
    const uint8_t *xor_bitmap = data + bih.size;

    img->width = width;
    img->height = height;
    img->channels = 4;
    img->pixels = calloc(width * height * 4, 1);

    for (int y = 0; y < height; y++) {
        const uint8_t *row =
            xor_bitmap + (height - 1 - y) * row_bytes;

        for (int x = 0; x < width; x++) {
            uint8_t *dst = img->pixels + (y * width + x) * 4;

            if (bpp == 32) {
                dst[2] = row[x * 4 + 0];
                dst[1] = row[x * 4 + 1];
                dst[0] = row[x * 4 + 2];
                dst[3] = row[x * 4 + 3];
            } else {
                dst[2] = row[x * 3 + 0];
                dst[1] = row[x * 3 + 1];
                dst[0] = row[x * 3 + 2];
                dst[3] = 255;
            }
        }
    }
    return 0;
}


static int is_png(const uint8_t *p) {
    return memcmp(p, "\x89PNG\r\n\x1a\n", 8) == 0;
}

int ico_load(const char *path, IcoFile *ico) {
    memset(ico, 0, sizeof(*ico));

    FILE *f = fopen(path, "rb");
    if (!f) return -1;

    fseek(f, 0, SEEK_END);
    size_t size = ftell(f);
    rewind(f);

    uint8_t *buf = malloc(size);
    fread(buf, 1, size, f);
    fclose(f);

    ICO_Dir *dir = (ICO_Dir *)buf;
    if (dir->type != 1) return -1;

    ico->image_count = dir->count;
    ico->images = calloc(dir->count, sizeof(IcoImage));

    ICO_Entry *entries = (ICO_Entry *)(buf + sizeof(ICO_Dir));

    for (int i = 0; i < dir->count; i++) {
        uint32_t off = entries[i].offset;
        uint32_t sz  = entries[i].size;

        const uint8_t *imgdata = buf + off;

        if (is_png(imgdata)) {
            /* PNG decode → user plugs libpng here */
            /* placeholder */
            printf("have png\n");
            continue;
        } else {
            decode_bmp_icon(imgdata, sz, &ico->images[i]);
        }
    }

    free(buf);
    return 0;
}
