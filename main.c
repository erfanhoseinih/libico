#include <stdio.h>
#include <stdlib.h>
#include "ico.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file.ico>\n", argv[0]);
        return 1;
    }

    const char *filename = argv[1];

    IcoFile ico;
    if (ico_load(filename, &ico) != 0) {
        fprintf(stderr, "Failed to load ICO file: %s\n", filename);
        return 1;
    }

    printf("ICO file: %s\n", filename);
    printf("Number of images: %d\n", ico.image_count);

    for (int i = 0; i < ico.image_count; i++) {
        IcoImage *img = &ico.images[i];
        printf("Image %d: %dx%d, channels=%d\n",
               i, img->width, img->height, img->channels);
    }

    // Free allocated pixels
    for (int i = 0; i < ico.image_count; i++) {
        free(ico.images[i].pixels);
    }
    free(ico.images);

    return 0;
}
