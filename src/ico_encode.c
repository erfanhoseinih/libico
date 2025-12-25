#include "ico_structs.h"
#include "ico.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>   
#include <string.h>  

static void wr16(FILE *f, uint16_t v) {
    fputc(v & 0xff, f);
    fputc(v >> 8, f);
}

static void wr32(FILE *f, uint32_t v) {
    wr16(f, v & 0xffff);
    wr16(f, v >> 16);
}

static void write_bmp_icon(FILE *f, const IcoImage *img) {
    int w = img->width;
    int h = img->height;

    BMP_Info bih = {
        .size = sizeof(BMP_Info),
        .width = w,
        .height = h * 2,
        .planes = 1,
        .bit_count = 32,
        .compression = 0,
        .image_size = w * h * 4
    };

    fwrite(&bih, sizeof(bih), 1, f);

    for (int y = h - 1; y >= 0; y--) {
        for (int x = 0; x < w; x++) {
            uint8_t *p = img->pixels + (y * w + x) * 4;
            fputc(p[2], f);
            fputc(p[1], f);
            fputc(p[0], f);
            fputc(p[3], f);
        }
    }

    /* AND mask */
    int mask_stride = ((w + 31) / 32) * 4;
    uint8_t *mask = calloc(mask_stride * h, 1);
    fwrite(mask, mask_stride * h, 1, f);
    free(mask);
}

int ico_save(const char *path, const IcoFile *ico) {
    FILE *f = fopen(path, "wb");
    if (!f) return -1;

    ICO_Dir dir = {0, 1, ico->image_count};
    fwrite(&dir, sizeof(dir), 1, f);

    long entry_pos = ftell(f);
    ICO_Entry *entries = calloc(ico->image_count, sizeof(ICO_Entry));
    fwrite(entries, sizeof(ICO_Entry), ico->image_count, f);

    for (int i = 0; i < ico->image_count; i++) {
        entries[i].width  = ico->images[i].width == 256 ? 0 : ico->images[i].width;
        entries[i].height = ico->images[i].height == 256 ? 0 : ico->images[i].height;
        entries[i].planes = 1;
        entries[i].bit_count = 32;
        entries[i].offset = ftell(f);

        write_bmp_icon(f, &ico->images[i]);
        entries[i].size = ftell(f) - entries[i].offset;
    }

    fseek(f, entry_pos, SEEK_SET);
    fwrite(entries, sizeof(ICO_Entry), ico->image_count, f);

    free(entries);
    fclose(f);
    return 0;
}

void ico_free(IcoFile *ico) {
    for (int i = 0; i < ico->image_count; i++)
        free(ico->images[i].pixels);
    free(ico->images);
}
