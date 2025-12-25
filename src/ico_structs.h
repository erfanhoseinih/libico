#pragma once
#include <stdint.h>

#pragma pack(push, 1)

/* ICONDIR */
typedef struct {
    uint16_t reserved;   // must be 0
    uint16_t type;       // 1 = ICO, 2 = CUR
    uint16_t count;      // number of images
} ICO_Dir;

/* ICONDIRENTRY */
typedef struct {
    uint8_t  width;      // 0 = 256
    uint8_t  height;     // 0 = 256
    uint8_t  color_count;
    uint8_t  reserved;
    uint16_t planes;
    uint16_t bit_count;
    uint32_t size;       // size of image data
    uint32_t offset;     // offset from file start
} ICO_Entry;

/* BITMAPINFOHEADER (DIB) */
typedef struct {
    uint32_t size;
    int32_t  width;
    int32_t  height;   // *2 (XOR + AND)
    uint16_t planes;
    uint16_t bit_count;
    uint32_t compression;
    uint32_t image_size;
    int32_t  x_ppm;
    int32_t  y_ppm;
    uint32_t clr_used;
    uint32_t clr_important;
} BMP_Info;

#pragma pack(pop)
