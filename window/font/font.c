// The window's typefaces, carried inside the program.
#include <stdint.h>
#include <string.h>

static const uint8_t regular[] = {
#embed "regular.ttf"
};
static const uint8_t semibold[] = {
#embed "semibold.ttf"
};
static const uint8_t mono[] = {
#embed "mono.ttf"
};
static const uint8_t monobold[] = {
#embed "monobold.ttf"
};

// Copies font file `which` into `out` when it fits in `room` bytes, and answers how long it is.
uint64_t fleam_font(int32_t which, uint8_t *out, uint64_t room) {
    const uint8_t *all[] = { regular, semibold, mono, monobold };
    const uint64_t sizes[] = { sizeof regular, sizeof semibold, sizeof mono, sizeof monobold };
    if (sizes[which] <= room) memcpy(out, all[which], sizes[which]);
    return sizes[which];
}
