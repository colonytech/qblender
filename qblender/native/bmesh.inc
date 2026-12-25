/* a register of the nest has a place at every address. it is known by its name, the cursor reaches it through these two, and whoever holds the nest says them */
#include <stdint.h>
uint64_t glean_nest_get(const void *cursor, uint64_t name, uint64_t at);
uint64_t *glean_nest_put(void *cursor, uint64_t name, uint64_t at);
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
static inline __attribute__((unused)) int64_t el(int64_t m, int64_t i) { return (m * INT64_C(1099511627776)) + i; }
static inline __attribute__((unused)) int64_t colour(int64_t t) { return (t == 17) || (t == 47); }
typedef struct bmesh {
    int64_t carry[2];
} bmesh;
_Static_assert(sizeof(bmesh) == sizeof(int64_t) * (2), "every byte is a register's");
_Static_assert(sizeof(bmesh) <= 4096, "nested cursor exceeds 4096 bytes");
static void edge_create(bmesh *w, int64_t m, int64_t a, int64_t b) {
    (*glean_nest_put(w, UINT64_C(10201778186013601572), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(9749946076185432654), (uint64_t)(m))))))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(10201778186013601572), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(9749946076185432654), (uint64_t)(m))))))) + (uint64_t)(a));
    (*glean_nest_put(w, UINT64_C(10201781484548486205), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(9749946076185432654), (uint64_t)(m))))))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(10201781484548486205), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(9749946076185432654), (uint64_t)(m))))))) + (uint64_t)(b));
    (*glean_nest_put(w, UINT64_C(9749946076185432654), (uint64_t)(m))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(9749946076185432654), (uint64_t)(m))) + (uint64_t)(1));
}
static void edge_create_back(bmesh *w, int64_t m, int64_t a, int64_t b) {
    (*glean_nest_put(w, UINT64_C(9749946076185432654), (uint64_t)(m))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(9749946076185432654), (uint64_t)(m))) - (uint64_t)(1));
    (*glean_nest_put(w, UINT64_C(10201781484548486205), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(9749946076185432654), (uint64_t)(m))))))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(10201781484548486205), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(9749946076185432654), (uint64_t)(m))))))) - (uint64_t)(b));
    (*glean_nest_put(w, UINT64_C(10201778186013601572), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(9749946076185432654), (uint64_t)(m))))))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(10201778186013601572), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(9749946076185432654), (uint64_t)(m))))))) - (uint64_t)(a));
}
static void corner_create(bmesh *w, int64_t m, int64_t v, int64_t e) {
    (*glean_nest_put(w, UINT64_C(5421751925339592282), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(1095176236669848250), (uint64_t)(m))))))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(5421751925339592282), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(1095176236669848250), (uint64_t)(m))))))) + (uint64_t)(v));
    (*glean_nest_put(w, UINT64_C(17687679825841086548), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(1095176236669848250), (uint64_t)(m))))))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(17687679825841086548), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(1095176236669848250), (uint64_t)(m))))))) + (uint64_t)(e));
    (*glean_nest_put(w, UINT64_C(1095176236669848250), (uint64_t)(m))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(1095176236669848250), (uint64_t)(m))) + (uint64_t)(1));
}
static void corner_create_back(bmesh *w, int64_t m, int64_t v, int64_t e) {
    (*glean_nest_put(w, UINT64_C(1095176236669848250), (uint64_t)(m))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(1095176236669848250), (uint64_t)(m))) - (uint64_t)(1));
    (*glean_nest_put(w, UINT64_C(17687679825841086548), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(1095176236669848250), (uint64_t)(m))))))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(17687679825841086548), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(1095176236669848250), (uint64_t)(m))))))) - (uint64_t)(e));
    (*glean_nest_put(w, UINT64_C(5421751925339592282), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(1095176236669848250), (uint64_t)(m))))))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(5421751925339592282), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(1095176236669848250), (uint64_t)(m))))))) - (uint64_t)(v));
}
static void face_create(bmesh *w, int64_t m) {
    (*glean_nest_put(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, (((uint64_t)glean_nest_get(w, UINT64_C(13542833571352464718), (uint64_t)(m))) + 1))))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, (((uint64_t)glean_nest_get(w, UINT64_C(13542833571352464718), (uint64_t)(m))) + 1))))) + (uint64_t)(((uint64_t)glean_nest_get(w, UINT64_C(1095176236669848250), (uint64_t)(m)))));
    (*glean_nest_put(w, UINT64_C(13542833571352464718), (uint64_t)(m))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(13542833571352464718), (uint64_t)(m))) + (uint64_t)(1));
}
static void face_create_back(bmesh *w, int64_t m) {
    (*glean_nest_put(w, UINT64_C(13542833571352464718), (uint64_t)(m))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(13542833571352464718), (uint64_t)(m))) - (uint64_t)(1));
    (*glean_nest_put(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, (((uint64_t)glean_nest_get(w, UINT64_C(13542833571352464718), (uint64_t)(m))) + 1))))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, (((uint64_t)glean_nest_get(w, UINT64_C(13542833571352464718), (uint64_t)(m))) + 1))))) - (uint64_t)(((uint64_t)glean_nest_get(w, UINT64_C(1095176236669848250), (uint64_t)(m)))));
}
static void layer_create(bmesh *w, int64_t m, int64_t L, int64_t kind, int64_t words) {
    (*glean_nest_put(w, UINT64_C(15103926963725999187), (uint64_t)(L))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(15103926963725999187), (uint64_t)(L))) + (uint64_t)(kind));
    (*glean_nest_put(w, UINT64_C(346133142133155276), (uint64_t)(L))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(346133142133155276), (uint64_t)(L))) + (uint64_t)(words));
    (*glean_nest_put(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(14619990606204287784), (uint64_t)(m))))))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(14619990606204287784), (uint64_t)(m))))))) + (uint64_t)(L));
    (*glean_nest_put(w, UINT64_C(14619990606204287784), (uint64_t)(m))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(14619990606204287784), (uint64_t)(m))) + (uint64_t)(1));
}
static void layer_create_back(bmesh *w, int64_t m, int64_t L, int64_t kind, int64_t words) {
    (*glean_nest_put(w, UINT64_C(14619990606204287784), (uint64_t)(m))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(14619990606204287784), (uint64_t)(m))) - (uint64_t)(1));
    (*glean_nest_put(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(14619990606204287784), (uint64_t)(m))))))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(14619990606204287784), (uint64_t)(m))))))) - (uint64_t)(L));
    (*glean_nest_put(w, UINT64_C(346133142133155276), (uint64_t)(L))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(346133142133155276), (uint64_t)(L))) - (uint64_t)(words));
    (*glean_nest_put(w, UINT64_C(15103926963725999187), (uint64_t)(L))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(15103926963725999187), (uint64_t)(L))) - (uint64_t)(kind));
}
static void layer_activate(bmesh *w, int64_t m, int64_t kind, int64_t L) {
    (*glean_nest_put(w, UINT64_C(15798709082796783607), (uint64_t)(el(m, kind)))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(15798709082796783607), (uint64_t)(el(m, kind)))) ^ (uint64_t)((L + 1)));
}
static void layer_activate_back(bmesh *w, int64_t m, int64_t kind, int64_t L) {
    (*glean_nest_put(w, UINT64_C(15798709082796783607), (uint64_t)(el(m, kind)))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(15798709082796783607), (uint64_t)(el(m, kind)))) ^ (uint64_t)((L + 1)));
}
static void layer_lay(bmesh *w, int64_t L, int64_t i, int64_t bits) {
    (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, i)))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, i)))) ^ (uint64_t)(bits));
}
static void layer_lay_back(bmesh *w, int64_t L, int64_t i, int64_t bits) {
    (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, i)))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, i)))) ^ (uint64_t)(bits));
}
static void tag(bmesh *w, int64_t m, int64_t kind, int64_t i, int64_t bits) {
    if (kind == 0) {
        (*glean_nest_put(w, UINT64_C(495513049813460879), (uint64_t)(el(m, i)))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(495513049813460879), (uint64_t)(el(m, i)))) ^ (uint64_t)(bits));
    }
    if (kind == 1) {
        (*glean_nest_put(w, UINT64_C(2561323282275309993), (uint64_t)(el(m, i)))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(2561323282275309993), (uint64_t)(el(m, i)))) ^ (uint64_t)(bits));
    }
    if (kind == 2) {
        (*glean_nest_put(w, UINT64_C(6053120448940944949), (uint64_t)(el(m, i)))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(6053120448940944949), (uint64_t)(el(m, i)))) ^ (uint64_t)(bits));
    }
}
static void tag_back(bmesh *w, int64_t m, int64_t kind, int64_t i, int64_t bits) {
    if (kind == 2) {
        (*glean_nest_put(w, UINT64_C(6053120448940944949), (uint64_t)(el(m, i)))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(6053120448940944949), (uint64_t)(el(m, i)))) ^ (uint64_t)(bits));
    }
    if (kind == 1) {
        (*glean_nest_put(w, UINT64_C(2561323282275309993), (uint64_t)(el(m, i)))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(2561323282275309993), (uint64_t)(el(m, i)))) ^ (uint64_t)(bits));
    }
    if (kind == 0) {
        (*glean_nest_put(w, UINT64_C(495513049813460879), (uint64_t)(el(m, i)))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(495513049813460879), (uint64_t)(el(m, i)))) ^ (uint64_t)(bits));
    }
}
static void create_vert(bmesh *w, int64_t m, int64_t cx, int64_t cy, int64_t cz) {
    (*glean_nest_put(w, UINT64_C(495513049813460879), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(495513049813460879), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) ^ (uint64_t)(2));
    (*glean_nest_put(w, UINT64_C(5796239947066070357), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) = (int64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(5796239947066070357), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) + (uint64_t)(cx));
    (*glean_nest_put(w, UINT64_C(5796238847554442146), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) = (int64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(5796238847554442146), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) + (uint64_t)(cy));
    (*glean_nest_put(w, UINT64_C(5796237748042813935), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) = (int64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(5796237748042813935), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) + (uint64_t)(cz));
    (*glean_nest_put(w, UINT64_C(8012437584961405828), (uint64_t)(m))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(8012437584961405828), (uint64_t)(m))) + (uint64_t)(1));
}
static void create_vert_back(bmesh *w, int64_t m, int64_t cx, int64_t cy, int64_t cz) {
    (*glean_nest_put(w, UINT64_C(8012437584961405828), (uint64_t)(m))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(8012437584961405828), (uint64_t)(m))) - (uint64_t)(1));
    (*glean_nest_put(w, UINT64_C(5796237748042813935), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) = (int64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(5796237748042813935), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) - (uint64_t)(cz));
    (*glean_nest_put(w, UINT64_C(5796238847554442146), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) = (int64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(5796238847554442146), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) - (uint64_t)(cy));
    (*glean_nest_put(w, UINT64_C(5796239947066070357), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) = (int64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(5796239947066070357), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) - (uint64_t)(cx));
    (*glean_nest_put(w, UINT64_C(495513049813460879), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) = (uint64_t)((uint64_t)(*glean_nest_put(w, UINT64_C(495513049813460879), (uint64_t)(el(m, ((uint64_t)glean_nest_get(w, UINT64_C(8012437584961405828), (uint64_t)(m))))))) ^ (uint64_t)(2));
}
static void flip_quad_tessellation(bmesh *w, int64_t m) {
    for (int32_t f = 0, end0 = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(13542833571352464718), (uint64_t)(m)))); f < end0; f++) {
        if (((((uint64_t)glean_nest_get(w, UINT64_C(6053120448940944949), (uint64_t)(el(m, f)))) & 1) != 0) && ((((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, (f + 1))))) - ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f))))) == 4)) {
            {
                const __auto_type first = ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f))));
                for (int32_t j = 0, end1 = (int32_t)(3); j < end1; j++) {
                    GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(5421751925339592282), (uint64_t)(el(m, (first + j))))), (*glean_nest_put(w, UINT64_C(5421751925339592282), (uint64_t)(el(m, ((first + j) + 1))))));
                    GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(17687679825841086548), (uint64_t)(el(m, (first + j))))), (*glean_nest_put(w, UINT64_C(17687679825841086548), (uint64_t)(el(m, ((first + j) + 1))))));
                }
                for (int32_t k = 0, end1 = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(14619990606204287784), (uint64_t)(m)))); k < end1; k++) {
                    {
                        const __auto_type L = ((uint64_t)glean_nest_get(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, k))));
                        {
                            const __auto_type n = ((uint64_t)glean_nest_get(w, UINT64_C(346133142133155276), (uint64_t)(L)));
                            for (int32_t j = 0, end2 = (int32_t)(3); j < end2; j++) {
                                for (int32_t i = 0, end3 = (int32_t)(n); i < end3; i++) {
                                    GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((first + j) * n) + i))))), (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, ((((first + j) + 1) * n) + i))))));
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
static void flip_quad_tessellation_back(bmesh *w, int64_t m) {
    for (int32_t f = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(13542833571352464718), (uint64_t)(m)))); f-- > 0;) {
        if (((((uint64_t)glean_nest_get(w, UINT64_C(6053120448940944949), (uint64_t)(el(m, f)))) & 1) != 0) && ((((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, (f + 1))))) - ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f))))) == 4)) {
            {
                const __auto_type first = ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f))));
                for (int32_t k = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(14619990606204287784), (uint64_t)(m)))); k-- > 0;) {
                    {
                        const __auto_type L = ((uint64_t)glean_nest_get(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, k))));
                        {
                            const __auto_type n = ((uint64_t)glean_nest_get(w, UINT64_C(346133142133155276), (uint64_t)(L)));
                            for (int32_t j = (int32_t)(3); j-- > 0;) {
                                for (int32_t i = (int32_t)(n); i-- > 0;) {
                                    GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((first + j) * n) + i))))), (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, ((((first + j) + 1) * n) + i))))));
                                }
                            }
                        }
                    }
                }
                for (int32_t j = (int32_t)(3); j-- > 0;) {
                    GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(17687679825841086548), (uint64_t)(el(m, (first + j))))), (*glean_nest_put(w, UINT64_C(17687679825841086548), (uint64_t)(el(m, ((first + j) + 1))))));
                    GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(5421751925339592282), (uint64_t)(el(m, (first + j))))), (*glean_nest_put(w, UINT64_C(5421751925339592282), (uint64_t)(el(m, ((first + j) + 1))))));
                }
            }
        }
    }
}
static void rotate_uvs(bmesh *w, int64_t m, int64_t use_ccw) {
    if (((uint64_t)glean_nest_get(w, UINT64_C(15798709082796783607), (uint64_t)(el(m, 49)))) != 0) {
        {
            const __auto_type L = (((uint64_t)glean_nest_get(w, UINT64_C(15798709082796783607), (uint64_t)(el(m, 49)))) - 1);
            {
                const __auto_type n = ((uint64_t)glean_nest_get(w, UINT64_C(346133142133155276), (uint64_t)(L)));
                for (int32_t f = 0, end0 = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(13542833571352464718), (uint64_t)(m)))); f < end0; f++) {
                    if ((((uint64_t)glean_nest_get(w, UINT64_C(6053120448940944949), (uint64_t)(el(m, f)))) & 1) != 0) {
                        {
                            const __auto_type first = ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f))));
                            {
                                const __auto_type size = (((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, (f + 1))))) - ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f)))));
                                if (use_ccw == 0) {
                                    for (int32_t j = 0, end1 = (int32_t)((size - 1)); j < end1; j++) {
                                        for (int32_t i = 0, end2 = (int32_t)(n); i < end2; i++) {
                                            GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((((first + size) - 1) - j) * n) + i))))), (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((((first + size) - 2) - j) * n) + i))))));
                                        }
                                    }
                                }
                                if (use_ccw != 0) {
                                    for (int32_t j = 0, end1 = (int32_t)((size - 1)); j < end1; j++) {
                                        for (int32_t i = 0, end2 = (int32_t)(n); i < end2; i++) {
                                            GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((first + j) * n) + i))))), (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, ((((first + j) + 1) * n) + i))))));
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
static void rotate_uvs_back(bmesh *w, int64_t m, int64_t use_ccw) {
    if (((uint64_t)glean_nest_get(w, UINT64_C(15798709082796783607), (uint64_t)(el(m, 49)))) != 0) {
        {
            const __auto_type L = (((uint64_t)glean_nest_get(w, UINT64_C(15798709082796783607), (uint64_t)(el(m, 49)))) - 1);
            {
                const __auto_type n = ((uint64_t)glean_nest_get(w, UINT64_C(346133142133155276), (uint64_t)(L)));
                for (int32_t f = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(13542833571352464718), (uint64_t)(m)))); f-- > 0;) {
                    if ((((uint64_t)glean_nest_get(w, UINT64_C(6053120448940944949), (uint64_t)(el(m, f)))) & 1) != 0) {
                        {
                            const __auto_type first = ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f))));
                            {
                                const __auto_type size = (((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, (f + 1))))) - ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f)))));
                                if (use_ccw != 0) {
                                    for (int32_t j = (int32_t)((size - 1)); j-- > 0;) {
                                        for (int32_t i = (int32_t)(n); i-- > 0;) {
                                            GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((first + j) * n) + i))))), (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, ((((first + j) + 1) * n) + i))))));
                                        }
                                    }
                                }
                                if (use_ccw == 0) {
                                    for (int32_t j = (int32_t)((size - 1)); j-- > 0;) {
                                        for (int32_t i = (int32_t)(n); i-- > 0;) {
                                            GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((((first + size) - 1) - j) * n) + i))))), (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((((first + size) - 2) - j) * n) + i))))));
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
static void reverse_uvs(bmesh *w, int64_t m) {
    if (((uint64_t)glean_nest_get(w, UINT64_C(15798709082796783607), (uint64_t)(el(m, 49)))) != 0) {
        {
            const __auto_type L = (((uint64_t)glean_nest_get(w, UINT64_C(15798709082796783607), (uint64_t)(el(m, 49)))) - 1);
            {
                const __auto_type n = ((uint64_t)glean_nest_get(w, UINT64_C(346133142133155276), (uint64_t)(L)));
                for (int32_t f = 0, end0 = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(13542833571352464718), (uint64_t)(m)))); f < end0; f++) {
                    if ((((uint64_t)glean_nest_get(w, UINT64_C(6053120448940944949), (uint64_t)(el(m, f)))) & 1) != 0) {
                        {
                            const __auto_type first = ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f))));
                            {
                                const __auto_type size = (((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, (f + 1))))) - ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f)))));
                                for (int32_t j = 0, end1 = (int32_t)((size / 2)); j < end1; j++) {
                                    for (int32_t i = 0, end2 = (int32_t)(n); i < end2; i++) {
                                        GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((first + j) * n) + i))))), (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((((first + size) - 1) - j) * n) + i))))));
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
static void reverse_uvs_back(bmesh *w, int64_t m) {
    if (((uint64_t)glean_nest_get(w, UINT64_C(15798709082796783607), (uint64_t)(el(m, 49)))) != 0) {
        {
            const __auto_type L = (((uint64_t)glean_nest_get(w, UINT64_C(15798709082796783607), (uint64_t)(el(m, 49)))) - 1);
            {
                const __auto_type n = ((uint64_t)glean_nest_get(w, UINT64_C(346133142133155276), (uint64_t)(L)));
                for (int32_t f = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(13542833571352464718), (uint64_t)(m)))); f-- > 0;) {
                    if ((((uint64_t)glean_nest_get(w, UINT64_C(6053120448940944949), (uint64_t)(el(m, f)))) & 1) != 0) {
                        {
                            const __auto_type first = ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f))));
                            {
                                const __auto_type size = (((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, (f + 1))))) - ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f)))));
                                for (int32_t j = (int32_t)((size / 2)); j-- > 0;) {
                                    for (int32_t i = (int32_t)(n); i-- > 0;) {
                                        GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((first + j) * n) + i))))), (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((((first + size) - 1) - j) * n) + i))))));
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
static void rotate_colors(bmesh *w, int64_t m, int64_t use_ccw, int64_t color_index) {
    for (int32_t k = 0, end0 = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(14619990606204287784), (uint64_t)(m)))); k < end0; k++) {
        if (colour(((uint64_t)glean_nest_get(w, UINT64_C(15103926963725999187), (uint64_t)(((uint64_t)glean_nest_get(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, k))))))))) {
            if (w->carry[0] == color_index) {
                {
                    const __auto_type L = ((uint64_t)glean_nest_get(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, k))));
                    {
                        const __auto_type n = ((uint64_t)glean_nest_get(w, UINT64_C(346133142133155276), (uint64_t)(L)));
                        for (int32_t f = 0, end1 = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(13542833571352464718), (uint64_t)(m)))); f < end1; f++) {
                            if ((((uint64_t)glean_nest_get(w, UINT64_C(6053120448940944949), (uint64_t)(el(m, f)))) & 1) != 0) {
                                {
                                    const __auto_type first = ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f))));
                                    {
                                        const __auto_type size = (((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, (f + 1))))) - ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f)))));
                                        if (use_ccw == 0) {
                                            for (int32_t j = 0, end2 = (int32_t)((size - 1)); j < end2; j++) {
                                                for (int32_t i = 0, end3 = (int32_t)(n); i < end3; i++) {
                                                    GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((((first + size) - 1) - j) * n) + i))))), (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((((first + size) - 2) - j) * n) + i))))));
                                                }
                                            }
                                        }
                                        if (use_ccw != 0) {
                                            for (int32_t j = 0, end2 = (int32_t)((size - 1)); j < end2; j++) {
                                                for (int32_t i = 0, end3 = (int32_t)(n); i < end3; i++) {
                                                    GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((first + j) * n) + i))))), (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, ((((first + j) + 1) * n) + i))))));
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
            w->carry[0] = (int64_t)((uint64_t)w->carry[0] + (uint64_t)(1));
        }
    }
    for (int32_t k = 0, end0 = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(14619990606204287784), (uint64_t)(m)))); k < end0; k++) {
        if (colour(((uint64_t)glean_nest_get(w, UINT64_C(15103926963725999187), (uint64_t)(((uint64_t)glean_nest_get(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, k))))))))) {
            w->carry[0] = (int64_t)((uint64_t)w->carry[0] - (uint64_t)(1));
        }
    }
}
static void rotate_colors_back(bmesh *w, int64_t m, int64_t use_ccw, int64_t color_index) {
    for (int32_t k = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(14619990606204287784), (uint64_t)(m)))); k-- > 0;) {
        if (colour(((uint64_t)glean_nest_get(w, UINT64_C(15103926963725999187), (uint64_t)(((uint64_t)glean_nest_get(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, k))))))))) {
            w->carry[0] = (int64_t)((uint64_t)w->carry[0] + (uint64_t)(1));
        }
    }
    for (int32_t k = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(14619990606204287784), (uint64_t)(m)))); k-- > 0;) {
        if (colour(((uint64_t)glean_nest_get(w, UINT64_C(15103926963725999187), (uint64_t)(((uint64_t)glean_nest_get(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, k))))))))) {
            w->carry[0] = (int64_t)((uint64_t)w->carry[0] - (uint64_t)(1));
            if (w->carry[0] == color_index) {
                {
                    const __auto_type L = ((uint64_t)glean_nest_get(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, k))));
                    {
                        const __auto_type n = ((uint64_t)glean_nest_get(w, UINT64_C(346133142133155276), (uint64_t)(L)));
                        for (int32_t f = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(13542833571352464718), (uint64_t)(m)))); f-- > 0;) {
                            if ((((uint64_t)glean_nest_get(w, UINT64_C(6053120448940944949), (uint64_t)(el(m, f)))) & 1) != 0) {
                                {
                                    const __auto_type first = ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f))));
                                    {
                                        const __auto_type size = (((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, (f + 1))))) - ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f)))));
                                        if (use_ccw != 0) {
                                            for (int32_t j = (int32_t)((size - 1)); j-- > 0;) {
                                                for (int32_t i = (int32_t)(n); i-- > 0;) {
                                                    GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((first + j) * n) + i))))), (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, ((((first + j) + 1) * n) + i))))));
                                                }
                                            }
                                        }
                                        if (use_ccw == 0) {
                                            for (int32_t j = (int32_t)((size - 1)); j-- > 0;) {
                                                for (int32_t i = (int32_t)(n); i-- > 0;) {
                                                    GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((((first + size) - 1) - j) * n) + i))))), (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((((first + size) - 2) - j) * n) + i))))));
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
static void reverse_colors(bmesh *w, int64_t m, int64_t color_index) {
    for (int32_t k = 0, end0 = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(14619990606204287784), (uint64_t)(m)))); k < end0; k++) {
        if (colour(((uint64_t)glean_nest_get(w, UINT64_C(15103926963725999187), (uint64_t)(((uint64_t)glean_nest_get(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, k))))))))) {
            if (w->carry[0] == color_index) {
                {
                    const __auto_type L = ((uint64_t)glean_nest_get(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, k))));
                    {
                        const __auto_type n = ((uint64_t)glean_nest_get(w, UINT64_C(346133142133155276), (uint64_t)(L)));
                        for (int32_t f = 0, end1 = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(13542833571352464718), (uint64_t)(m)))); f < end1; f++) {
                            if ((((uint64_t)glean_nest_get(w, UINT64_C(6053120448940944949), (uint64_t)(el(m, f)))) & 1) != 0) {
                                {
                                    const __auto_type first = ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f))));
                                    {
                                        const __auto_type size = (((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, (f + 1))))) - ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f)))));
                                        for (int32_t j = 0, end2 = (int32_t)((size / 2)); j < end2; j++) {
                                            for (int32_t i = 0, end3 = (int32_t)(n); i < end3; i++) {
                                                GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((first + j) * n) + i))))), (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((((first + size) - 1) - j) * n) + i))))));
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            w->carry[0] = (int64_t)((uint64_t)w->carry[0] + (uint64_t)(1));
        }
    }
    for (int32_t k = 0, end0 = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(14619990606204287784), (uint64_t)(m)))); k < end0; k++) {
        if (colour(((uint64_t)glean_nest_get(w, UINT64_C(15103926963725999187), (uint64_t)(((uint64_t)glean_nest_get(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, k))))))))) {
            w->carry[0] = (int64_t)((uint64_t)w->carry[0] - (uint64_t)(1));
        }
    }
}
static void reverse_colors_back(bmesh *w, int64_t m, int64_t color_index) {
    for (int32_t k = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(14619990606204287784), (uint64_t)(m)))); k-- > 0;) {
        if (colour(((uint64_t)glean_nest_get(w, UINT64_C(15103926963725999187), (uint64_t)(((uint64_t)glean_nest_get(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, k))))))))) {
            w->carry[0] = (int64_t)((uint64_t)w->carry[0] + (uint64_t)(1));
        }
    }
    for (int32_t k = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(14619990606204287784), (uint64_t)(m)))); k-- > 0;) {
        if (colour(((uint64_t)glean_nest_get(w, UINT64_C(15103926963725999187), (uint64_t)(((uint64_t)glean_nest_get(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, k))))))))) {
            w->carry[0] = (int64_t)((uint64_t)w->carry[0] - (uint64_t)(1));
            if (w->carry[0] == color_index) {
                {
                    const __auto_type L = ((uint64_t)glean_nest_get(w, UINT64_C(8158445526096315166), (uint64_t)(el(m, k))));
                    {
                        const __auto_type n = ((uint64_t)glean_nest_get(w, UINT64_C(346133142133155276), (uint64_t)(L)));
                        for (int32_t f = (int32_t)(((uint64_t)glean_nest_get(w, UINT64_C(13542833571352464718), (uint64_t)(m)))); f-- > 0;) {
                            if ((((uint64_t)glean_nest_get(w, UINT64_C(6053120448940944949), (uint64_t)(el(m, f)))) & 1) != 0) {
                                {
                                    const __auto_type first = ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f))));
                                    {
                                        const __auto_type size = (((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, (f + 1))))) - ((uint64_t)glean_nest_get(w, UINT64_C(13710630170283419270), (uint64_t)(el(m, f)))));
                                        for (int32_t j = (int32_t)((size / 2)); j-- > 0;) {
                                            for (int32_t i = (int32_t)(n); i-- > 0;) {
                                                GLEAN_SWAP(uint64_t, (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((first + j) * n) + i))))), (*glean_nest_put(w, UINT64_C(3840938282984940499), (uint64_t)(el(L, (((((first + size) - 1) - j) * n) + i))))));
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
