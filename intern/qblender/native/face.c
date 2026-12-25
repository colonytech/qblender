/* face.c: the face blender calls. it holds the scene's law as glean printed it and nothing of its own about the scene.
 * blender's camera, light and cube come in through the laws aims, suns and turns. every pixel of the picture is asked of
 * sees. what an observer leaves in lit goes out here and is gone: that is the boundary.
 * this is a direct face for the render engine. the page, the bank and the root of softspace's own boundary come after it. */
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "scene.inc"

typedef struct { scene w; float line[256]; } face;

/* the world at rest, laid to the picture's size. sub is how many observers stand along each side of a pixel */
void *qb_open(int wide, int tall, int sub) {
    face *f = calloc(1, sizeof *f);
    if (!f) return 0;
    lays(&f->w, (int64_t)wide * sub, (int64_t)tall * sub, 256 * sub);
    for (int i = 0; i < 256; i++) { const double c = i / 255.0; f->line[i] = (float)(c <= 0.04045 ? c / 12.92 : pow((c + 0.055) / 1.055, 2.4)); }
    return f;
}
void qb_aim(void *at, int64_t turn, int64_t lift, int64_t back, int64_t glass) { aims(&((face *)at)->w, turn, lift, back, glass); }
void qb_sun(void *at, int64_t across, int64_t up, int64_t toward) { suns(&((face *)at)->w, across, up, toward); }
void qb_turn(void *at, int64_t a) { turns(&((face *)at)->w, a); }
void qb_cross(void *at, int64_t n) { if (n >= 0) crosses(&((face *)at)->w, n); else crosses_back(&((face *)at)->w, -n); }
int64_t qb_bytes(void) { return (int64_t)sizeof(scene); }

/* the picture, bottom row first as blender keeps it, in linear light. it gives back how many grains the observers met */
uint64_t qb_render(void *at, float *rgba, int sub) {
    face *f = at; scene *w = &f->w;
    const int W = (int)w->wide[0] / sub, H = (int)w->tall[0] / sub; uint64_t met = 0;
    const float part = 1.0f / (float)(sub * sub);
    for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
        float r = 0, g = 0, b = 0;
        for (int j = 0; j < sub; j++) for (int i = 0; i < sub; i++) {
            sees(w, x * sub + i, y * sub + j);
            const uint64_t p = w->lit[0]; w->lit[0] = 0;
            r += f->line[p & 255]; g += f->line[(p >> 8) & 255]; b += f->line[(p >> 16) & 255]; met += p >> 32;
        }
        float *o = rgba + ((size_t)(H - 1 - y) * W + x) * 4;
        o[0] = r * part; o[1] = g * part; o[2] = b * part; o[3] = 1.0f;
    }
    return met;
}
/* out and back: the same laws read from their end leave the world as it was laid. 0 when it does */
int qb_returns(void *at) {
    face *f = at; scene was = f->w;
    aims(&f->w, 123456789, -7654321, 4242, 77); suns(&f->w, 900, -800, 700); turns(&f->w, 1234567); crosses(&f->w, 1000003);
    crosses_back(&f->w, 1000003); turns_back(&f->w, 1234567); suns_back(&f->w, 900, -800, 700); aims_back(&f->w, 123456789, -7654321, 4242, 77);
    return memcmp(&was, &f->w, sizeof was) != 0;
}
void qb_close(void *at) { free(at); }
