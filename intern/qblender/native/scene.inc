#ifndef GLEAN_SAID
#define GLEAN_SAID
#include <stddef.h>
#include <stdint.h>
/* with GLEAN_TRUE every number the theorem asks for is looked at, and at the end it says how many were not so */
#ifdef GLEAN_TRUE
#include <stdio.h>
static int64_t glean_asked, glean_wrong;
#define glean_true(c) ((void)(glean_asked++, glean_wrong += !(c)))
static __attribute__((destructor)) void glean_says(void) { fprintf(stderr, "%lld numbers were asked for and %lld of them were wrong\n", (long long)glean_asked, (long long)glean_wrong); }
static inline __attribute__((unused)) uint64_t glean_sum(const void *p, size_t n) {
    const unsigned char *b = (const unsigned char *)p; uint64_t h = 1469598103934665603u;
    for (size_t i = 0; i < n; i++) h = (h ^ b[i]) * 1099511628211u;
    return h;
}
#else
#define glean_true(c) ((void)0)
#endif
/* v + e in the m numbers from lo on, for a v that is one of them */
static inline __attribute__((unused)) int32_t glean_round(int32_t v, int32_t e, int32_t lo, int32_t m) {
    v += e % m; v -= m & -(v >= lo + m); v += m & -(v < lo);
    return v;
}
static inline __attribute__((unused)) int64_t glean_rest(int64_t a, int64_t m) { const int64_t r = a % m; return r < 0 ? r + m : r; }
/* numbers with thirty-two bits after the point. the product and the quotient are worked out on twice the width, so nothing is rounded but the last bit */
static inline __attribute__((unused)) int64_t glean_mulq(int64_t a, int64_t b) { return (int64_t)(((__int128)a * b) >> 32); }
static inline __attribute__((unused)) uint64_t glean_div128(uint64_t hi, uint64_t lo, uint64_t d) {
#if defined(__x86_64__)
    uint64_t q, r; __asm__("divq %4" : "=a"(q), "=d"(r) : "a"(lo), "d"(hi), "r"(d) : "cc"); (void)r; return q;
#else
    return (uint64_t)((((unsigned __int128)hi << 64) | lo) / d);
#endif
}
static inline __attribute__((unused)) int64_t glean_divq(int64_t a, int64_t b) {
    const uint64_t ua = a < 0 ? 0 - (uint64_t)a : (uint64_t)a, ub = b < 0 ? 0 - (uint64_t)b : (uint64_t)b, most = UINT64_MAX >> 1;
    if (b == 0) return 0;
    uint64_t q = (ua >> 32) >= ub ? most : glean_div128(ua >> 32, ua << 32, ub);
    if (q > most) q = most;
    return (a < 0) != (b < 0) ? -(int64_t)q : (int64_t)q;
}
/* the largest number whose square is not more than n, for n under 2^126. the machine is asked for a first guess and no more:
   the guess is brought home on whole numbers, so the answer is the same on every machine */
static inline __attribute__((unused)) uint64_t glean_root128(unsigned __int128 n) {
    const uint64_t hi = (uint64_t)(n >> 64);
    int s = hi ? 64 - __builtin_clzll(hi) : 0;
    if (n == 0) return 0;
    s += s & 1;
    uint64_t r = (uint64_t)__builtin_sqrt((double)(uint64_t)(n >> s)) << (s / 2);
    if (r == 0) r = 1;
    if (s && hi < r) r = (r + glean_div128(hi, (uint64_t)n, r)) / 2;
    while ((unsigned __int128)r * r > n) r--;
    while ((unsigned __int128)(r + 1) * (r + 1) <= n) r++;
    return r;
}
static inline __attribute__((unused)) int64_t glean_sqrtq(int64_t a) { return a <= 0 ? 0 : (int64_t)glean_root128((unsigned __int128)(uint64_t)a << 32); }
/* the long side of a corner, and the root of a product: both squares are kept whole on twice the width, so small numbers lose nothing */
static inline __attribute__((unused)) int64_t glean_hypq(int64_t a, int64_t b) {
    const uint64_t x = a < 0 ? 0 - (uint64_t)a : (uint64_t)a, y = b < 0 ? 0 - (uint64_t)b : (uint64_t)b;
    if ((x | y) >> 62) return (int64_t)glean_root128((unsigned __int128)(x >> 1) * (x >> 1) + (unsigned __int128)(y >> 1) * (y >> 1)) * 2;
    return (int64_t)glean_root128((unsigned __int128)x * x + (unsigned __int128)y * y);
}
static inline __attribute__((unused)) int64_t glean_rootq(int64_t a, int64_t b) {
    if (a == 0 || b == 0 || (a < 0) != (b < 0)) return 0;
    return (int64_t)glean_root128((unsigned __int128)(a < 0 ? 0 - (uint64_t)a : (uint64_t)a) * (b < 0 ? 0 - (uint64_t)b : (uint64_t)b));
}
static inline __attribute__((unused)) int64_t glean_log2q(int64_t a) {
    if (a <= 0) return -(INT64_C(64) << 32);
    const int e = 63 - __builtin_clzll((uint64_t)a);
    int64_t r = (int64_t)(e - 32) * (INT64_C(1) << 32);
    uint64_t m = e >= 32 ? (uint64_t)a >> (e - 32) : (uint64_t)a << (32 - e);
    for (int i = 31; i >= 12; i--) { m = (uint64_t)(((unsigned __int128)m * m) >> 32); if (m >= (UINT64_C(2) << 32)) { m >>= 1; r |= INT64_C(1) << i; } }
    return r;
}
/* numbers the way a machine holds them. a single is its thirty-two bits with the sign carried up, a double is its sixty-four, and what
   is no number has one pattern. each word is the one answer the standard names, so any two machines say the same */
#if defined(__clang__)
#pragma STDC FP_CONTRACT OFF
#elif defined(__GNUC__)
#pragma GCC optimize("fp-contract=off")
#endif
static inline __attribute__((unused)) float glean_f(int64_t a) { union { uint32_t u; float f; } c; c.u = (uint32_t)a; return c.f; }
static inline __attribute__((unused)) double glean_d(int64_t a) { union { uint64_t u; double f; } c; c.u = (uint64_t)a; return c.f; }
static inline __attribute__((unused)) int64_t glean_fb(float f) { union { uint32_t u; float f; } c; c.f = f; return f != f ? INT64_C(0x7fc00000) : (int64_t)(int32_t)c.u; }
static inline __attribute__((unused)) int64_t glean_db(double f) { union { uint64_t u; double f; } c; c.f = f; return f != f ? INT64_C(0x7ff8000000000000) : (int64_t)c.u; }
#define GLEAN_FLOAT(n, T, get, e) static inline __attribute__((unused)) int64_t glean_##n(int64_t a, int64_t b) { const T x = get(a), y = get(b); return e; }
GLEAN_FLOAT(addf, float, glean_f, glean_fb(x + y)) GLEAN_FLOAT(subf, float, glean_f, glean_fb(x - y)) GLEAN_FLOAT(mulf, float, glean_f, glean_fb(x * y)) GLEAN_FLOAT(divf, float, glean_f, glean_fb(x / y))
GLEAN_FLOAT(remf, float, glean_f, glean_fb(__builtin_fmodf(x, y))) GLEAN_FLOAT(cmpf, float, glean_f, x < y ? -1 : x > y ? 1 : x == y ? 0 : 2)
GLEAN_FLOAT(addd, double, glean_d, glean_db(x + y)) GLEAN_FLOAT(subd, double, glean_d, glean_db(x - y)) GLEAN_FLOAT(muld, double, glean_d, glean_db(x * y)) GLEAN_FLOAT(divd, double, glean_d, glean_db(x / y))
GLEAN_FLOAT(remd, double, glean_d, glean_db(__builtin_fmod(x, y))) GLEAN_FLOAT(cmpd, double, glean_d, x < y ? -1 : x > y ? 1 : x == y ? 0 : 2)
static inline __attribute__((unused)) int64_t glean_fmaf(int64_t a, int64_t b, int64_t c) { return glean_fb(__builtin_fmaf(glean_f(a), glean_f(b), glean_f(c))); }
static inline __attribute__((unused)) int64_t glean_fmad(int64_t a, int64_t b, int64_t c) { return glean_db(__builtin_fma(glean_d(a), glean_d(b), glean_d(c))); }
static inline __attribute__((unused)) int64_t glean_sqrtd(int64_t a) { return glean_db(__builtin_sqrt(glean_d(a))); }
static inline __attribute__((unused)) int64_t glean_ftod(int64_t a) { return glean_db((double)glean_f(a)); }
static inline __attribute__((unused)) int64_t glean_dtof(int64_t a) { return glean_fb((float)glean_d(a)); }
static inline __attribute__((unused)) int64_t glean_itof(int64_t a) { return glean_fb((float)(int32_t)a); }
static inline __attribute__((unused)) int64_t glean_ltof(int64_t a) { return glean_fb((float)a); }
static inline __attribute__((unused)) int64_t glean_itod(int64_t a) { return glean_db((double)(int32_t)a); }
static inline __attribute__((unused)) int64_t glean_ltod(int64_t a) { return glean_db((double)a); }
/* a whole number from one with a fraction: toward nothing, held at both ends, and nothing for what is no number */
static inline __attribute__((unused)) int64_t glean_ftoi(int64_t a) { const float x = glean_f(a); return x != x ? 0 : x >= 2147483648.0f ? INT32_MAX : x <= -2147483648.0f ? INT32_MIN : (int32_t)x; }
static inline __attribute__((unused)) int64_t glean_ftol(int64_t a) { const float x = glean_f(a); return x != x ? 0 : x >= 9223372036854775808.0f ? INT64_MAX : x <= -9223372036854775808.0f ? INT64_MIN : (int64_t)x; }
static inline __attribute__((unused)) int64_t glean_dtoi(int64_t a) { const double x = glean_d(a); return x != x ? 0 : x >= 2147483648.0 ? INT32_MAX : x <= -2147483648.0 ? INT32_MIN : (int32_t)x; }
static inline __attribute__((unused)) int64_t glean_dtol(int64_t a) { const double x = glean_d(a); return x != x ? 0 : x >= 9223372036854775808.0 ? INT64_MAX : x <= -9223372036854775808.0 ? INT64_MIN : (int64_t)x; }
/* a whole number of sixty-four bits, carried around at the ends: a sum, a difference, a product, and its bits moved up or down with nothing brought in */
static inline __attribute__((unused)) int64_t glean_addl(int64_t a, int64_t b) { return (int64_t)((uint64_t)a + (uint64_t)b); }
static inline __attribute__((unused)) int64_t glean_subl(int64_t a, int64_t b) { return (int64_t)((uint64_t)a - (uint64_t)b); }
static inline __attribute__((unused)) int64_t glean_mull(int64_t a, int64_t b) { return (int64_t)((uint64_t)a * (uint64_t)b); }
static inline __attribute__((unused)) int64_t glean_shll(int64_t a, int64_t s) { return (int64_t)((uint64_t)a << (s & 63)); }
static inline __attribute__((unused)) int64_t glean_shrl(int64_t a, int64_t s) { return (int64_t)((uint64_t)a >> (s & 63)); }
#define GLEAN_SWAP(T, a, b) do { const T s_ = (a); (a) = (b); (b) = s_; } while (0)
/* a mod m and b mod n change places */
#define GLEAN_TRADE(A, a, m, B, b, n) do { \
    const int64_t m_ = (m), n_ = (n), a_ = (a), b_ = (b); int64_t p_, q_; \
    glean_true(m_ > 0 && n_ > 0); \
    const int64_t r_ = glean_rest(a_, m_), s_ = glean_rest(b_, n_); \
    glean_true(!__builtin_mul_overflow((a_ - r_) / m_, n_, &p_) && !__builtin_add_overflow(p_, s_, &p_) && p_ == (A)p_); \
    glean_true(!__builtin_mul_overflow((b_ - s_) / n_, m_, &q_) && !__builtin_add_overflow(q_, r_, &q_) && q_ == (B)q_); \
    p_ = (a_ - r_) / m_ * n_ + s_; q_ = (b_ - s_) / n_ * m_ + r_; \
    (a) = (A)p_; (b) = (B)q_; } while (0)
#endif
static inline __attribute__((unused)) int64_t lo2(int64_t a, int64_t b) { return (a < b) ? a : b; }
static inline __attribute__((unused)) int64_t hi2(int64_t a, int64_t b) { return (a > b) ? a : b; }
static inline __attribute__((unused)) int64_t clamp(int64_t v, int64_t lo, int64_t hi) { return (v < lo) ? lo : ((v > hi) ? hi : v); }
static inline __attribute__((unused)) int64_t fold(int64_t a) { return (((a >> 30) & 1) != 0) ? (1073741824 - (a & 1073741823)) : (a & 1073741823); }
static inline __attribute__((unused)) int64_t wave(int64_t z) { return (z * (51472 - ((((z * z) >> 15) * (21166 - ((((z * z) >> 15) * 2611) >> 15))) >> 15))) >> 16; }
static inline __attribute__((unused)) int64_t sinu(int64_t a) { return (((a >> 31) & 1) != 0) ? (0 - wave((fold(a) >> 15))) : wave((fold(a) >> 15)); }
static inline __attribute__((unused)) int64_t cosu(int64_t a) { return sinu(((a + 1073741824) & INT64_C(4294967295))); }
static inline __attribute__((unused)) int64_t hash(int64_t a, int64_t b, int64_t c) { return (((a * 73856093) ^ (b * 19349663)) ^ (c * 83492791)) & 1048575; }
static inline __attribute__((unused)) int64_t never(void) { return INT64_C(4611686018427387904); }
static inline __attribute__((unused)) int64_t near(int64_t o, int64_t d, int64_t h) { return (d == 0) ? (((o > (0 - h)) && (o < h)) ? (0 - never()) : never()) : lo2(((((0 - h) - o) << 16) / d), (((h - o) << 16) / d)); }
static inline __attribute__((unused)) int64_t far(int64_t o, int64_t d, int64_t h) { return (d == 0) ? (((o > (0 - h)) && (o < h)) ? never() : (0 - never())) : hi2(((((0 - h) - o) << 16) / d), (((h - o) << 16) / d)); }
static inline __attribute__((unused)) int64_t half(void) { return 65536; }
static inline __attribute__((unused)) int64_t grain(void) { return 2048; }
static inline __attribute__((unused)) int64_t focal(int64_t h, int64_t l) { return ((h * 7) / 5) + l; }
static inline __attribute__((unused)) int64_t around(int64_t a) { return (536870912 + a) & INT64_C(4294967295); }
static inline __attribute__((unused)) int64_t above(int64_t a) { return clamp((417542144 + a), 310000000, 1000000000); }
static inline __attribute__((unused)) int64_t away(int64_t a) { return clamp((458752 + a), 196608, 3276800); }
static inline __attribute__((unused)) int64_t sunx(void) { return 0 - 9011; }
static inline __attribute__((unused)) int64_t suny(void) { return 12780; }
static inline __attribute__((unused)) int64_t sunz(void) { return 4915; }
static inline __attribute__((unused)) int64_t place(int64_t g, int64_t c) { return (g * c) + (c / 2); }
static inline __attribute__((unused)) int64_t bead(int64_t a, int64_t b, int64_t q) { return clamp((256 - ((((a * a) + (b * b)) * 160) / (q * q))), 96, 256); }
static inline __attribute__((unused)) int64_t tilt(int64_t a, int64_t b, int64_t la, int64_t lb, int64_t q) { return ((a * la) + (b * lb)) / (2 * q); }
static inline __attribute__((unused)) int64_t seen(int64_t tt, int64_t f) { return clamp(((((262144 * grain()) / (hi2(tt, 1) * f)) - 512) / 4), 0, 256); }
static inline __attribute__((unused)) int64_t soft(int64_t s, int64_t k) { return 256 - (((256 - s) * k) >> 8); }
static inline __attribute__((unused)) int64_t glow(int64_t base, int64_t light, int64_t s) { return (((base * (88 + ((200 * light) >> 14))) >> 8) * s) >> 8; }
static inline __attribute__((unused)) int64_t haze(int64_t tt) { return clamp(((tt - 1500) / 40), 0, 230); }
static inline __attribute__((unused)) int64_t blend(int64_t c, int64_t far2, int64_t k) { return ((c * (256 - k)) + (far2 * k)) >> 8; }
static inline __attribute__((unused)) int64_t colour(int64_t r, int64_t g, int64_t b) { return ((INT64_C(4278190080) | (clamp(b, 0, 255) << 16)) | (clamp(g, 0, 255) << 8)) | clamp(r, 0, 255); }
typedef struct scene {
    uint64_t child[2];
    int64_t t[1];
    int64_t wide[1];
    int64_t tall[1];
    int64_t fine[1];
    int64_t rec[2];
    uint64_t lit[1];
    int64_t yaw[1];
    int64_t pitch[1];
    int64_t dist[1];
    int64_t held[2];
    int64_t moved[1];
    int64_t lens[1];
    int64_t sun[2];
    int64_t sunup[1];
    uint32_t spin[1];
    uint32_t speed[1];
} scene;
_Static_assert(sizeof(scene) == sizeof(uint64_t) * (2) + sizeof(int64_t) * (1) + sizeof(int64_t) * (1) + sizeof(int64_t) * (1) + sizeof(int64_t) * (1) + sizeof(int64_t) * (2) + sizeof(uint64_t) * (1) + sizeof(int64_t) * (1) + sizeof(int64_t) * (1) + sizeof(int64_t) * (1) + sizeof(int64_t) * (2) + sizeof(int64_t) * (1) + sizeof(int64_t) * (1) + sizeof(int64_t) * (2) + sizeof(int64_t) * (1) + sizeof(uint32_t) * (1) + sizeof(uint32_t) * (1), "every byte is a register's");
_Static_assert(sizeof(scene) <= 4096, "nested cursor exceeds 4096 bytes");
static void lays(scene *w, int64_t across, int64_t down, int64_t f) {
    w->wide[0] = (int64_t)((uint64_t)w->wide[0] + (uint64_t)(across));
    w->tall[0] = (int64_t)((uint64_t)w->tall[0] + (uint64_t)(down));
    w->fine[0] = (int64_t)((uint64_t)w->fine[0] + (uint64_t)(f));
}
static void lays_back(scene *w, int64_t across, int64_t down, int64_t f) {
    w->fine[0] = (int64_t)((uint64_t)w->fine[0] - (uint64_t)(f));
    w->tall[0] = (int64_t)((uint64_t)w->tall[0] - (uint64_t)(down));
    w->wide[0] = (int64_t)((uint64_t)w->wide[0] - (uint64_t)(across));
}
static void aims(scene *w, int64_t turn, int64_t lift, int64_t back, int64_t glass) {
    w->yaw[0] = (int64_t)((uint64_t)w->yaw[0] + (uint64_t)(turn));
    w->pitch[0] = (int64_t)((uint64_t)w->pitch[0] + (uint64_t)(lift));
    w->dist[0] = (int64_t)((uint64_t)w->dist[0] + (uint64_t)(back));
    w->lens[0] = (int64_t)((uint64_t)w->lens[0] + (uint64_t)(glass));
}
static void aims_back(scene *w, int64_t turn, int64_t lift, int64_t back, int64_t glass) {
    w->lens[0] = (int64_t)((uint64_t)w->lens[0] - (uint64_t)(glass));
    w->dist[0] = (int64_t)((uint64_t)w->dist[0] - (uint64_t)(back));
    w->pitch[0] = (int64_t)((uint64_t)w->pitch[0] - (uint64_t)(lift));
    w->yaw[0] = (int64_t)((uint64_t)w->yaw[0] - (uint64_t)(turn));
}
static void suns(scene *w, int64_t across, int64_t up, int64_t toward) {
    w->sun[0] = (int64_t)((uint64_t)w->sun[0] + (uint64_t)(across));
    w->sunup[0] = (int64_t)((uint64_t)w->sunup[0] + (uint64_t)(up));
    w->sun[1] = (int64_t)((uint64_t)w->sun[1] + (uint64_t)(toward));
}
static void suns_back(scene *w, int64_t across, int64_t up, int64_t toward) {
    w->sun[1] = (int64_t)((uint64_t)w->sun[1] - (uint64_t)(toward));
    w->sunup[0] = (int64_t)((uint64_t)w->sunup[0] - (uint64_t)(up));
    w->sun[0] = (int64_t)((uint64_t)w->sun[0] - (uint64_t)(across));
}
static void turns(scene *w, int64_t a) {
    w->spin[0] = (uint32_t)((uint32_t)w->spin[0] + (uint32_t)(a));
}
static void turns_back(scene *w, int64_t a) {
    w->spin[0] = (uint32_t)((uint32_t)w->spin[0] - (uint32_t)(a));
}
static void spins(scene *w, int64_t j) {
    w->spin[0] = (uint32_t)((uint32_t)w->spin[0] + (uint32_t)((((w->speed[0] != 0) && (j < 32)) ? ((2982616 << j) & INT64_C(4294967295)) : 0)));
}
static void spins_back(scene *w, int64_t j) {
    w->spin[0] = (uint32_t)((uint32_t)w->spin[0] - (uint32_t)((((w->speed[0] != 0) && (j < 32)) ? ((2982616 << j) & INT64_C(4294967295)) : 0)));
}
static void crosses(scene *w, int64_t n) {
    for (int32_t j = 0, end0 = (int32_t)(63); j < end0; j++) {
        if ((n >> j) & 1) {
            w->spin[0] = (uint32_t)((uint32_t)w->spin[0] + (uint32_t)((((w->speed[0] != 0) && (j < 32)) ? ((2982616 << j) & INT64_C(4294967295)) : 0)));
        }
    }
    w->t[0] = (int64_t)((uint64_t)w->t[0] + (uint64_t)(n));
}
static void crosses_back(scene *w, int64_t n) {
    w->t[0] = (int64_t)((uint64_t)w->t[0] - (uint64_t)(n));
    for (int32_t j = (int32_t)(63); j-- > 0;) {
        if ((n >> j) & 1) {
            w->spin[0] = (uint32_t)((uint32_t)w->spin[0] - (uint32_t)((((w->speed[0] != 0) && (j < 32)) ? ((2982616 << j) & INT64_C(4294967295)) : 0)));
        }
    }
}
static void grabs(scene *w, int64_t x, int64_t y) {
    w->rec[0] = (int64_t)((uint64_t)w->rec[0] + (uint64_t)(x));
    w->rec[1] = (int64_t)((uint64_t)w->rec[1] + (uint64_t)(y));
    GLEAN_SWAP(int64_t, w->held[0], w->rec[0]);
    GLEAN_SWAP(int64_t, w->held[1], w->rec[1]);
}
static void grabs_back(scene *w, int64_t x, int64_t y) {
    GLEAN_SWAP(int64_t, w->held[1], w->rec[1]);
    GLEAN_SWAP(int64_t, w->held[0], w->rec[0]);
    w->rec[1] = (int64_t)((uint64_t)w->rec[1] - (uint64_t)(y));
    w->rec[0] = (int64_t)((uint64_t)w->rec[0] - (uint64_t)(x));
}
static void orbits(scene *w, int64_t x, int64_t y) {
    w->rec[0] = (int64_t)((uint64_t)w->rec[0] + (uint64_t)(x));
    w->rec[1] = (int64_t)((uint64_t)w->rec[1] + (uint64_t)(y));
    GLEAN_SWAP(int64_t, w->held[0], w->rec[0]);
    GLEAN_SWAP(int64_t, w->held[1], w->rec[1]);
    w->yaw[0] = (int64_t)((uint64_t)w->yaw[0] + (uint64_t)(((w->rec[0] - w->held[0]) * 2400000)));
    w->pitch[0] = (int64_t)((uint64_t)w->pitch[0] + (uint64_t)(((w->held[1] - w->rec[1]) * 1200000)));
    w->moved[0] = (int64_t)((uint64_t)w->moved[0] + (uint64_t)(1));
}
static void orbits_back(scene *w, int64_t x, int64_t y) {
    w->moved[0] = (int64_t)((uint64_t)w->moved[0] - (uint64_t)(1));
    w->pitch[0] = (int64_t)((uint64_t)w->pitch[0] - (uint64_t)(((w->held[1] - w->rec[1]) * 1200000)));
    w->yaw[0] = (int64_t)((uint64_t)w->yaw[0] - (uint64_t)(((w->rec[0] - w->held[0]) * 2400000)));
    GLEAN_SWAP(int64_t, w->held[1], w->rec[1]);
    GLEAN_SWAP(int64_t, w->held[0], w->rec[0]);
    w->rec[1] = (int64_t)((uint64_t)w->rec[1] - (uint64_t)(y));
    w->rec[0] = (int64_t)((uint64_t)w->rec[0] - (uint64_t)(x));
}
static void frees(scene *w, int64_t x, int64_t y) {
    if (w->moved[0] == 0) {
        w->speed[0] = (uint32_t)((uint32_t)w->speed[0] ^ (uint32_t)(1));
    }
    GLEAN_SWAP(int64_t, w->moved[0], w->rec[0]);
}
static void frees_back(scene *w, int64_t x, int64_t y) {
    GLEAN_SWAP(int64_t, w->moved[0], w->rec[0]);
    if (w->moved[0] == 0) {
        w->speed[0] = (uint32_t)((uint32_t)w->speed[0] ^ (uint32_t)(1));
    }
}
static void touches(scene *w, int64_t kind, int64_t x, int64_t y) {
    if (kind == 0) {
        w->rec[0] = (int64_t)((uint64_t)w->rec[0] + (uint64_t)(x));
        w->rec[1] = (int64_t)((uint64_t)w->rec[1] + (uint64_t)(y));
        GLEAN_SWAP(int64_t, w->held[0], w->rec[0]);
        GLEAN_SWAP(int64_t, w->held[1], w->rec[1]);
    }
    if (kind == 1) {
        w->rec[0] = (int64_t)((uint64_t)w->rec[0] + (uint64_t)(x));
        w->rec[1] = (int64_t)((uint64_t)w->rec[1] + (uint64_t)(y));
        GLEAN_SWAP(int64_t, w->held[0], w->rec[0]);
        GLEAN_SWAP(int64_t, w->held[1], w->rec[1]);
        w->yaw[0] = (int64_t)((uint64_t)w->yaw[0] + (uint64_t)(((w->rec[0] - w->held[0]) * 2400000)));
        w->pitch[0] = (int64_t)((uint64_t)w->pitch[0] + (uint64_t)(((w->held[1] - w->rec[1]) * 1200000)));
        w->moved[0] = (int64_t)((uint64_t)w->moved[0] + (uint64_t)(1));
    }
    if (kind == 2) {
        if (w->moved[0] == 0) {
            w->speed[0] = (uint32_t)((uint32_t)w->speed[0] ^ (uint32_t)(1));
        }
        GLEAN_SWAP(int64_t, w->moved[0], w->rec[0]);
    }
}
static void touches_back(scene *w, int64_t kind, int64_t x, int64_t y) {
    if (kind == 2) {
        GLEAN_SWAP(int64_t, w->moved[0], w->rec[0]);
        if (w->moved[0] == 0) {
            w->speed[0] = (uint32_t)((uint32_t)w->speed[0] ^ (uint32_t)(1));
        }
    }
    if (kind == 1) {
        w->moved[0] = (int64_t)((uint64_t)w->moved[0] - (uint64_t)(1));
        w->pitch[0] = (int64_t)((uint64_t)w->pitch[0] - (uint64_t)(((w->held[1] - w->rec[1]) * 1200000)));
        w->yaw[0] = (int64_t)((uint64_t)w->yaw[0] - (uint64_t)(((w->rec[0] - w->held[0]) * 2400000)));
        GLEAN_SWAP(int64_t, w->held[1], w->rec[1]);
        GLEAN_SWAP(int64_t, w->held[0], w->rec[0]);
        w->rec[1] = (int64_t)((uint64_t)w->rec[1] - (uint64_t)(y));
        w->rec[0] = (int64_t)((uint64_t)w->rec[0] - (uint64_t)(x));
    }
    if (kind == 0) {
        GLEAN_SWAP(int64_t, w->held[1], w->rec[1]);
        GLEAN_SWAP(int64_t, w->held[0], w->rec[0]);
        w->rec[1] = (int64_t)((uint64_t)w->rec[1] - (uint64_t)(y));
        w->rec[0] = (int64_t)((uint64_t)w->rec[0] - (uint64_t)(x));
    }
}
static void sees(scene *w, int64_t x, int64_t y) {
    {
        const __auto_type ya = around(w->yaw[0]);
        {
            const __auto_type pa = above(w->pitch[0]);
            {
                const __auto_type sy = sinu(ya);
                {
                    const __auto_type cy = cosu(ya);
                    {
                        const __auto_type sp = sinu(pa);
                        {
                            const __auto_type cp = cosu(pa);
                            {
                                const __auto_type dd = away(w->dist[0]);
                                {
                                    const __auto_type ox = ((((dd * cp) >> 14) * sy) >> 14);
                                    {
                                        const __auto_type oy = ((dd * sp) >> 14);
                                        {
                                            const __auto_type oz = ((((dd * cp) >> 14) * cy) >> 14);
                                            {
                                                const __auto_type u = (x - (w->wide[0] / 2));
                                                {
                                                    const __auto_type v = ((w->tall[0] / 2) - y);
                                                    {
                                                        const __auto_type f = focal(w->tall[0], w->lens[0]);
                                                        {
                                                            const __auto_type kx = (sunx() + w->sun[0]);
                                                            {
                                                                const __auto_type ky = (suny() + w->sunup[0]);
                                                                {
                                                                    const __auto_type kz = (sunz() + w->sun[1]);
                                                                    {
                                                                        const __auto_type dx = (((u * cy) - (v * ((sp * sy) >> 14))) - (f * ((cp * sy) >> 14)));
                                                                        {
                                                                            const __auto_type dy = ((v * cp) - (f * sp));
                                                                            {
                                                                                const __auto_type dz = (((0 - (u * sy)) - (v * ((sp * cy) >> 14))) - (f * ((cp * cy) >> 14)));
                                                                                {
                                                                                    const __auto_type ss = sinu(w->spin[0]);
                                                                                    {
                                                                                        const __auto_type cs = cosu(w->spin[0]);
                                                                                        {
                                                                                            const __auto_type lox = (((ox * cs) + (oz * ss)) >> 14);
                                                                                            {
                                                                                                const __auto_type loz = (((oz * cs) - (ox * ss)) >> 14);
                                                                                                {
                                                                                                    const __auto_type ldx = (((dx * cs) + (dz * ss)) >> 14);
                                                                                                    {
                                                                                                        const __auto_type ldz = (((dz * cs) - (dx * ss)) >> 14);
                                                                                                        {
                                                                                                            const __auto_type llx = (((kx * cs) + (kz * ss)) >> 14);
                                                                                                            {
                                                                                                                const __auto_type llz = (((kz * cs) - (kx * ss)) >> 14);
                                                                                                                {
                                                                                                                    const __auto_type h = half();
                                                                                                                    {
                                                                                                                        const __auto_type q = (grain() / 2);
                                                                                                                        {
                                                                                                                            const __auto_type nx = near(lox, ldx, h);
                                                                                                                            {
                                                                                                                                const __auto_type ny = near(oy, dy, h);
                                                                                                                                {
                                                                                                                                    const __auto_type nz = near(loz, ldz, h);
                                                                                                                                    {
                                                                                                                                        const __auto_type n = hi2(hi2(nx, ny), nz);
                                                                                                                                        {
                                                                                                                                            const __auto_type m = lo2(lo2(far(lox, ldx, h), far(oy, dy, h)), far(loz, ldz, h));
                                                                                                                                            if ((n <= m) && (n > 0)) {
                                                                                                                                                {
                                                                                                                                                    const __auto_type px = (lox + ((ldx * n) >> 16));
                                                                                                                                                    {
                                                                                                                                                        const __auto_type py = (oy + ((dy * n) >> 16));
                                                                                                                                                        {
                                                                                                                                                            const __auto_type pz = (loz + ((ldz * n) >> 16));
                                                                                                                                                            {
                                                                                                                                                                const __auto_type ax = ((nx == n) ? 0 : ((ny == n) ? 1 : 2));
                                                                                                                                                                {
                                                                                                                                                                    const __auto_type face = ((ax == 0) ? ((px > 0) ? llx : (0 - llx)) : ((ax == 1) ? ((py > 0) ? ky : (0 - ky)) : ((pz > 0) ? llz : (0 - llz))));
                                                                                                                                                                    {
                                                                                                                                                                        const __auto_type a1 = ((ax == 0) ? py : px);
                                                                                                                                                                        {
                                                                                                                                                                            const __auto_type a2 = ((ax == 2) ? py : pz);
                                                                                                                                                                            {
                                                                                                                                                                                const __auto_type l1 = ((ax == 0) ? ky : llx);
                                                                                                                                                                                {
                                                                                                                                                                                    const __auto_type l2 = ((ax == 2) ? ky : llz);
                                                                                                                                                                                    {
                                                                                                                                                                                        const __auto_type g1 = clamp(((a1 + h) / grain()), 0, 63);
                                                                                                                                                                                        {
                                                                                                                                                                                            const __auto_type g2 = clamp(((a2 + h) / grain()), 0, 63);
                                                                                                                                                                                            {
                                                                                                                                                                                                const __auto_type o1 = ((a1 + h) - place(g1, grain()));
                                                                                                                                                                                                {
                                                                                                                                                                                                    const __auto_type o2 = ((a2 + h) - place(g2, grain()));
                                                                                                                                                                                                    {
                                                                                                                                                                                                        const __auto_type k = seen(n, w->fine[0]);
                                                                                                                                                                                                        {
                                                                                                                                                                                                            const __auto_type light = clamp((face + ((tilt(o1, o2, l1, l2, q) * k) >> 8)), 0, 16384);
                                                                                                                                                                                                            {
                                                                                                                                                                                                                const __auto_type base = (200 + (((hash(g1, g2, ((ax * 2) + ((face > 0) ? 1 : 0))) & 31) * k) >> 8));
                                                                                                                                                                                                                {
                                                                                                                                                                                                                    const __auto_type c = glow(base, light, soft(bead(o1, o2, q), k));
                                                                                                                                                                                                                    w->lit[0] = (uint64_t)((uint64_t)w->lit[0] ^ (uint64_t)((colour(c, ((c * 250) >> 8), ((c * 238) >> 8)) | INT64_C(4294967296))));
                                                                                                                                                                                                                }
                                                                                                                                                                                                            }
                                                                                                                                                                                                        }
                                                                                                                                                                                                    }
                                                                                                                                                                                                }
                                                                                                                                                                                            }
                                                                                                                                                                                        }
                                                                                                                                                                                    }
                                                                                                                                                                                }
                                                                                                                                                                            }
                                                                                                                                                                        }
                                                                                                                                                                    }
                                                                                                                                                                }
                                                                                                                                                            }
                                                                                                                                                        }
                                                                                                                                                    }
                                                                                                                                                }
                                                                                                                                            }
                                                                                                                                            if (!((n <= m) && (n > 0))) {
                                                                                                                                                {
                                                                                                                                                    const __auto_type tg = ((((0 - h) - oy) << 16) / lo2(dy, (0 - 1)));
                                                                                                                                                    {
                                                                                                                                                        const __auto_type gx = (ox + ((dx * tg) >> 16));
                                                                                                                                                        {
                                                                                                                                                            const __auto_type gz = (oz + ((dz * tg) >> 16));
                                                                                                                                                            {
                                                                                                                                                                const __auto_type c1 = ((gx + INT64_C(1099511627776)) / grain());
                                                                                                                                                                {
                                                                                                                                                                    const __auto_type c2 = ((gz + INT64_C(1099511627776)) / grain());
                                                                                                                                                                    {
                                                                                                                                                                        const __auto_type o1 = ((gx + INT64_C(1099511627776)) - place(c1, grain()));
                                                                                                                                                                        {
                                                                                                                                                                            const __auto_type o2 = ((gz + INT64_C(1099511627776)) - place(c2, grain()));
                                                                                                                                                                            {
                                                                                                                                                                                const __auto_type glx = (((gx * cs) + (gz * ss)) >> 14);
                                                                                                                                                                                {
                                                                                                                                                                                    const __auto_type glz = (((gz * cs) - (gx * ss)) >> 14);
                                                                                                                                                                                    {
                                                                                                                                                                                        const __auto_type n2 = hi2(hi2(near(glx, llx, h), near((1 - h), ky, h)), near(glz, llz, h));
                                                                                                                                                                                        {
                                                                                                                                                                                            const __auto_type m2 = lo2(lo2(far(glx, llx, h), far((1 - h), ky, h)), far(glz, llz, h));
                                                                                                                                                                                            {
                                                                                                                                                                                                const __auto_type dark = ((n2 <= m2) && (m2 > 0));
                                                                                                                                                                                                {
                                                                                                                                                                                                    const __auto_type k = seen(tg, w->fine[0]);
                                                                                                                                                                                                    {
                                                                                                                                                                                                        const __auto_type light = (dark ? 0 : clamp((ky + ((tilt(o1, o2, kx, kz, q) * k) >> 8)), 0, 16384));
                                                                                                                                                                                                        {
                                                                                                                                                                                                            const __auto_type base = (178 + (((hash(c1, c2, 7) & 15) * k) >> 8));
                                                                                                                                                                                                            {
                                                                                                                                                                                                                const __auto_type c = glow(base, light, soft(bead(o1, o2, q), k));
                                                                                                                                                                                                                {
                                                                                                                                                                                                                    const __auto_type z = haze(tg);
                                                                                                                                                                                                                    w->lit[0] = (uint64_t)((uint64_t)w->lit[0] ^ (uint64_t)((colour(blend(c, 196, z), blend(((c * 252) >> 8), 204, z), blend(((c * 246) >> 8), 214, z)) | (dark ? INT64_C(8589934592) : INT64_C(4294967296)))));
                                                                                                                                                                                                                }
                                                                                                                                                                                                            }
                                                                                                                                                                                                        }
                                                                                                                                                                                                    }
                                                                                                                                                                                                }
                                                                                                                                                                                            }
                                                                                                                                                                                        }
                                                                                                                                                                                    }
                                                                                                                                                                                }
                                                                                                                                                                            }
                                                                                                                                                                        }
                                                                                                                                                                    }
                                                                                                                                                                }
                                                                                                                                                            }
                                                                                                                                                        }
                                                                                                                                                    }
                                                                                                                                                }
                                                                                                                                            }
                                                                                                                                        }
                                                                                                                                    }
                                                                                                                                }
                                                                                                                            }
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
static void sees_back(scene *w, int64_t x, int64_t y) {
    {
        const __auto_type ya = around(w->yaw[0]);
        {
            const __auto_type pa = above(w->pitch[0]);
            {
                const __auto_type sy = sinu(ya);
                {
                    const __auto_type cy = cosu(ya);
                    {
                        const __auto_type sp = sinu(pa);
                        {
                            const __auto_type cp = cosu(pa);
                            {
                                const __auto_type dd = away(w->dist[0]);
                                {
                                    const __auto_type ox = ((((dd * cp) >> 14) * sy) >> 14);
                                    {
                                        const __auto_type oy = ((dd * sp) >> 14);
                                        {
                                            const __auto_type oz = ((((dd * cp) >> 14) * cy) >> 14);
                                            {
                                                const __auto_type u = (x - (w->wide[0] / 2));
                                                {
                                                    const __auto_type v = ((w->tall[0] / 2) - y);
                                                    {
                                                        const __auto_type f = focal(w->tall[0], w->lens[0]);
                                                        {
                                                            const __auto_type kx = (sunx() + w->sun[0]);
                                                            {
                                                                const __auto_type ky = (suny() + w->sunup[0]);
                                                                {
                                                                    const __auto_type kz = (sunz() + w->sun[1]);
                                                                    {
                                                                        const __auto_type dx = (((u * cy) - (v * ((sp * sy) >> 14))) - (f * ((cp * sy) >> 14)));
                                                                        {
                                                                            const __auto_type dy = ((v * cp) - (f * sp));
                                                                            {
                                                                                const __auto_type dz = (((0 - (u * sy)) - (v * ((sp * cy) >> 14))) - (f * ((cp * cy) >> 14)));
                                                                                {
                                                                                    const __auto_type ss = sinu(w->spin[0]);
                                                                                    {
                                                                                        const __auto_type cs = cosu(w->spin[0]);
                                                                                        {
                                                                                            const __auto_type lox = (((ox * cs) + (oz * ss)) >> 14);
                                                                                            {
                                                                                                const __auto_type loz = (((oz * cs) - (ox * ss)) >> 14);
                                                                                                {
                                                                                                    const __auto_type ldx = (((dx * cs) + (dz * ss)) >> 14);
                                                                                                    {
                                                                                                        const __auto_type ldz = (((dz * cs) - (dx * ss)) >> 14);
                                                                                                        {
                                                                                                            const __auto_type llx = (((kx * cs) + (kz * ss)) >> 14);
                                                                                                            {
                                                                                                                const __auto_type llz = (((kz * cs) - (kx * ss)) >> 14);
                                                                                                                {
                                                                                                                    const __auto_type h = half();
                                                                                                                    {
                                                                                                                        const __auto_type q = (grain() / 2);
                                                                                                                        {
                                                                                                                            const __auto_type nx = near(lox, ldx, h);
                                                                                                                            {
                                                                                                                                const __auto_type ny = near(oy, dy, h);
                                                                                                                                {
                                                                                                                                    const __auto_type nz = near(loz, ldz, h);
                                                                                                                                    {
                                                                                                                                        const __auto_type n = hi2(hi2(nx, ny), nz);
                                                                                                                                        {
                                                                                                                                            const __auto_type m = lo2(lo2(far(lox, ldx, h), far(oy, dy, h)), far(loz, ldz, h));
                                                                                                                                            if (!((n <= m) && (n > 0))) {
                                                                                                                                                {
                                                                                                                                                    const __auto_type tg = ((((0 - h) - oy) << 16) / lo2(dy, (0 - 1)));
                                                                                                                                                    {
                                                                                                                                                        const __auto_type gx = (ox + ((dx * tg) >> 16));
                                                                                                                                                        {
                                                                                                                                                            const __auto_type gz = (oz + ((dz * tg) >> 16));
                                                                                                                                                            {
                                                                                                                                                                const __auto_type c1 = ((gx + INT64_C(1099511627776)) / grain());
                                                                                                                                                                {
                                                                                                                                                                    const __auto_type c2 = ((gz + INT64_C(1099511627776)) / grain());
                                                                                                                                                                    {
                                                                                                                                                                        const __auto_type o1 = ((gx + INT64_C(1099511627776)) - place(c1, grain()));
                                                                                                                                                                        {
                                                                                                                                                                            const __auto_type o2 = ((gz + INT64_C(1099511627776)) - place(c2, grain()));
                                                                                                                                                                            {
                                                                                                                                                                                const __auto_type glx = (((gx * cs) + (gz * ss)) >> 14);
                                                                                                                                                                                {
                                                                                                                                                                                    const __auto_type glz = (((gz * cs) - (gx * ss)) >> 14);
                                                                                                                                                                                    {
                                                                                                                                                                                        const __auto_type n2 = hi2(hi2(near(glx, llx, h), near((1 - h), ky, h)), near(glz, llz, h));
                                                                                                                                                                                        {
                                                                                                                                                                                            const __auto_type m2 = lo2(lo2(far(glx, llx, h), far((1 - h), ky, h)), far(glz, llz, h));
                                                                                                                                                                                            {
                                                                                                                                                                                                const __auto_type dark = ((n2 <= m2) && (m2 > 0));
                                                                                                                                                                                                {
                                                                                                                                                                                                    const __auto_type k = seen(tg, w->fine[0]);
                                                                                                                                                                                                    {
                                                                                                                                                                                                        const __auto_type light = (dark ? 0 : clamp((ky + ((tilt(o1, o2, kx, kz, q) * k) >> 8)), 0, 16384));
                                                                                                                                                                                                        {
                                                                                                                                                                                                            const __auto_type base = (178 + (((hash(c1, c2, 7) & 15) * k) >> 8));
                                                                                                                                                                                                            {
                                                                                                                                                                                                                const __auto_type c = glow(base, light, soft(bead(o1, o2, q), k));
                                                                                                                                                                                                                {
                                                                                                                                                                                                                    const __auto_type z = haze(tg);
                                                                                                                                                                                                                    w->lit[0] = (uint64_t)((uint64_t)w->lit[0] ^ (uint64_t)((colour(blend(c, 196, z), blend(((c * 252) >> 8), 204, z), blend(((c * 246) >> 8), 214, z)) | (dark ? INT64_C(8589934592) : INT64_C(4294967296)))));
                                                                                                                                                                                                                }
                                                                                                                                                                                                            }
                                                                                                                                                                                                        }
                                                                                                                                                                                                    }
                                                                                                                                                                                                }
                                                                                                                                                                                            }
                                                                                                                                                                                        }
                                                                                                                                                                                    }
                                                                                                                                                                                }
                                                                                                                                                                            }
                                                                                                                                                                        }
                                                                                                                                                                    }
                                                                                                                                                                }
                                                                                                                                                            }
                                                                                                                                                        }
                                                                                                                                                    }
                                                                                                                                                }
                                                                                                                                            }
                                                                                                                                            if ((n <= m) && (n > 0)) {
                                                                                                                                                {
                                                                                                                                                    const __auto_type px = (lox + ((ldx * n) >> 16));
                                                                                                                                                    {
                                                                                                                                                        const __auto_type py = (oy + ((dy * n) >> 16));
                                                                                                                                                        {
                                                                                                                                                            const __auto_type pz = (loz + ((ldz * n) >> 16));
                                                                                                                                                            {
                                                                                                                                                                const __auto_type ax = ((nx == n) ? 0 : ((ny == n) ? 1 : 2));
                                                                                                                                                                {
                                                                                                                                                                    const __auto_type face = ((ax == 0) ? ((px > 0) ? llx : (0 - llx)) : ((ax == 1) ? ((py > 0) ? ky : (0 - ky)) : ((pz > 0) ? llz : (0 - llz))));
                                                                                                                                                                    {
                                                                                                                                                                        const __auto_type a1 = ((ax == 0) ? py : px);
                                                                                                                                                                        {
                                                                                                                                                                            const __auto_type a2 = ((ax == 2) ? py : pz);
                                                                                                                                                                            {
                                                                                                                                                                                const __auto_type l1 = ((ax == 0) ? ky : llx);
                                                                                                                                                                                {
                                                                                                                                                                                    const __auto_type l2 = ((ax == 2) ? ky : llz);
                                                                                                                                                                                    {
                                                                                                                                                                                        const __auto_type g1 = clamp(((a1 + h) / grain()), 0, 63);
                                                                                                                                                                                        {
                                                                                                                                                                                            const __auto_type g2 = clamp(((a2 + h) / grain()), 0, 63);
                                                                                                                                                                                            {
                                                                                                                                                                                                const __auto_type o1 = ((a1 + h) - place(g1, grain()));
                                                                                                                                                                                                {
                                                                                                                                                                                                    const __auto_type o2 = ((a2 + h) - place(g2, grain()));
                                                                                                                                                                                                    {
                                                                                                                                                                                                        const __auto_type k = seen(n, w->fine[0]);
                                                                                                                                                                                                        {
                                                                                                                                                                                                            const __auto_type light = clamp((face + ((tilt(o1, o2, l1, l2, q) * k) >> 8)), 0, 16384);
                                                                                                                                                                                                            {
                                                                                                                                                                                                                const __auto_type base = (200 + (((hash(g1, g2, ((ax * 2) + ((face > 0) ? 1 : 0))) & 31) * k) >> 8));
                                                                                                                                                                                                                {
                                                                                                                                                                                                                    const __auto_type c = glow(base, light, soft(bead(o1, o2, q), k));
                                                                                                                                                                                                                    w->lit[0] = (uint64_t)((uint64_t)w->lit[0] ^ (uint64_t)((colour(c, ((c * 250) >> 8), ((c * 238) >> 8)) | INT64_C(4294967296))));
                                                                                                                                                                                                                }
                                                                                                                                                                                                            }
                                                                                                                                                                                                        }
                                                                                                                                                                                                    }
                                                                                                                                                                                                }
                                                                                                                                                                                            }
                                                                                                                                                                                        }
                                                                                                                                                                                    }
                                                                                                                                                                                }
                                                                                                                                                                            }
                                                                                                                                                                        }
                                                                                                                                                                    }
                                                                                                                                                                }
                                                                                                                                                            }
                                                                                                                                                        }
                                                                                                                                                    }
                                                                                                                                                }
                                                                                                                                            }
                                                                                                                                        }
                                                                                                                                    }
                                                                                                                                }
                                                                                                                            }
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
static void lights(scene *w, int64_t x, int64_t y, int64_t under) {
    w->lit[0] = (uint64_t)((uint64_t)w->lit[0] ^ (uint64_t)(under));
}
static void lights_back(scene *w, int64_t x, int64_t y, int64_t under) {
    w->lit[0] = (uint64_t)((uint64_t)w->lit[0] ^ (uint64_t)(under));
}
static void rests(scene *w, int64_t x, int64_t y, int64_t span, int64_t since) {
    if ((w->speed[0] == 0) && (w->moved[0] == 0)) {
        w->rec[0] = (int64_t)((uint64_t)w->rec[0] + (uint64_t)(1));
    }
}
static void rests_back(scene *w, int64_t x, int64_t y, int64_t span, int64_t since) {
    if ((w->speed[0] == 0) && (w->moved[0] == 0)) {
        w->rec[0] = (int64_t)((uint64_t)w->rec[0] - (uint64_t)(1));
    }
}
static void tells(scene *w) {
    w->rec[0] = (int64_t)((uint64_t)w->rec[0] + (uint64_t)(262144));
}
static void tells_back(scene *w) {
    w->rec[0] = (int64_t)((uint64_t)w->rec[0] - (uint64_t)(262144));
}
