#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>

typedef struct {
    char *name_en;
    char *name_ar;
    float tz;
    float lat;
    float lng;
} place;

// `places` are added by place-mk.js
// PLACES_HERE

void print_place(place p) {
    printf("export PRAYER_PLACE='%s'\n", p.name_en);
    printf("export PRAYER_TZ=%.2f\n", p.tz);
    printf("export PRAYER_LAT=%f\n", p.lat);
    printf("export PRAYER_LNG=%f\n", p.lng);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("usage: prayer-place [NAME]\n");
        return 1;
    }

    char *target = argv[1];
    char *sub;
    for (int i = 0; i < places_len; ++i) {
        if ((sub = strcasestr(places[i].name_en, target)) != NULL ||
            (sub = strcasestr(places[i].name_ar, target)) != NULL) {
            print_place(places[i]);
            break;
        }
    }
    
    return 0;
}
