/* qblender: the machine.

   a program is a list of instructions. an instruction names a law and gives it seven numbers. it comes in through one pbit
   bank and one qbit page, fifteen instructions to the page's window, and the law it names is done on the nest. read from
   its end, the same program takes everything back: the root, the clock and the page return, and the nest keeps nothing.

   every law here is what glean printed. this file holds no law of its own: it carries instructions to them and says what
   the nest came to. */
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define GLEAN_NEST_HERE
#include "../stack/glean/nest.h"
#include "../stack/qbit/nested/boundary.h"
#include "../stack/qbit/nested/native/pbit/pbit_window.h"
#include "../native/machine.inc"

typedef struct { const char *name; unsigned world, law, given, blender; } qb_op;
extern const qb_op qb_ops[];
extern const unsigned qb_nops, qb_nworlds;
extern void *(*const qb_cursor[])(void);
extern unsigned (*const qb_bytes[])(void);
extern void (*const qb_call[])(unsigned, int, const int64_t *);

enum { FIELDS = 8, BLOCK = 15 };
_Static_assert(START + FIELDS * BLOCK <= 128, "fifteen instructions of eight words fit the window of the page");
typedef struct { uint64_t *word; size_t used, room; } program;

static struct { glean_nest *nest; machine cursor; qr_page page; int back; } M;

static uint64_t fold(uint64_t h, uint64_t v) { h = (h ^ v) * UINT64_C(0x9E3779B97F4A7C15); return h ^ (h >> 29); }
/* where everything stands: the nest's root, and with it whatever the worlds' cursors hold. nothing anywhere is 0 */
static uint64_t standing(void) {
    uint64_t root = glean_nest_settle(M.nest), held = 0;
    for (unsigned k = 0; k < qb_nworlds; k++) {
        const unsigned char *c = qb_cursor[k]();
        for (unsigned i = 0; i < qb_bytes[k](); i++) if (c[i]) held ^= fold(fold(UINT64_C(0xBE5466CF34E90C6C), (uint64_t)k << 32 | i), c[i]) | 1;
    }
    return root ^ held;
}
static const char *act(const uint64_t *f) {
    if (f[0] >= qb_nops) return "an instruction names no law";
    int64_t a[FIELDS - 1];
    for (int i = 0; i < FIELDS - 1; i++) a[i] = (int64_t)f[1 + i];
    qb_call[qb_ops[f[0]].world](qb_ops[f[0]].law, M.back, a);
    const uint64_t delta = standing() ^ M.cursor.root[0];
    if (M.back) step_back(&M.cursor, (int64_t)delta); else step(&M.cursor, (int64_t)delta);
    qr_put(&M.page, ROOT, M.cursor.root[0]);
    qr_put(&M.page, CLOCK, M.cursor.clock[0]);
    return NULL;
}
static int fill(void *ctx, uint32_t offset, uint64_t word) {
    qr_page *p = ctx;
    const unsigned i = START + offset;
    if (qr_read(p, i)) return 1;
    qr_put(p, i, word);
    return qr_read(p, i) != word;
}
/* the tape of qbit, for instructions of eight words: a window through the bank into the page, done, and taken out again */
static const char *feed(const program *p, int reverse, size_t *rewound) {
    const size_t count = p->used / FIELDS;
    if (!pbit_window_empty()) return "pbit asks for an empty, intact bank";
    M.back = reverse;
    for (size_t left = count; left;) {
        const size_t n = left < BLOCK ? left : BLOCK, first = reverse ? left - n : count - left;
        const uint64_t *src = p->word + first * FIELDS;
        const char *err = pbit_visit_window(src, (uint32_t)(n * FIELDS), fill, &M.page);
        if (err) return err;
        qr_put(&M.page, COUNT, n);
        if (!qr_intact(&M.page)) return "the page is not whole on the way in";
        *rewound += n * FIELDS;
        for (size_t i = 0; i < n; i++) {
            const unsigned pos = START + FIELDS * (unsigned)(reverse ? n - 1 - i : i);
            uint64_t f[FIELDS];
            for (unsigned k = 0; k < FIELDS; k++) f[k] = qr_read(&M.page, pos + k);
            if ((err = act(f))) return err;
        }
        if (qr_read(&M.page, COUNT) != n || !qr_intact(&M.page)) return "the page is not whole on the way out";
        for (unsigned k = 0; k < n * FIELDS; k++) {
            const uint64_t v = qr_read(&M.page, START + k) ^ src[k];
            if (v) return "an instruction changed while it was done";
            qr_put(&M.page, START + k, v);
        }
        qr_put(&M.page, COUNT, qr_read(&M.page, COUNT) ^ n);
        left -= n;
    }
    return NULL;
}
static const char *read_program(const char *path, program *p, uint64_t *operators) {
    FILE *f = strcmp(path, "-") ? fopen(path, "r") : stdin;
    if (!f) return "the program cannot be opened";
    char line[1024];
    while (fgets(line, sizeof line, f)) {
        char *name = strtok(line, " \t\r\n");
        if (!name || *name == '#') continue;
        unsigned op = 0;
        while (op < qb_nops && strcmp(qb_ops[op].name, name)) op++;
        if (op == qb_nops) { fprintf(stderr, "qblender: %s is not a law that is written\n", name); return "the program names a law that is not written"; }
        if (p->used + FIELDS > p->room) { p->room = p->room ? p->room * 2 : 4096; p->word = realloc(p->word, p->room * sizeof *p->word); if (!p->word) return "this machine holds no more"; }
        uint64_t *w = p->word + p->used;
        memset(w, 0, FIELDS * sizeof *w); w[0] = op;
        unsigned given = 0;
        for (char *t; (t = strtok(NULL, " \t\r\n"));) { if (given == FIELDS - 1) return "an instruction takes seven numbers"; w[1 + given++] = *t == '-' ? (uint64_t)strtoll(t, NULL, 0) : strtoull(t, NULL, 0); }
        if (given != qb_ops[op].given) { fprintf(stderr, "qblender: %s is given %u numbers and takes %u\n", name, given, qb_ops[op].given); return "an instruction is not given what its law takes"; }
        p->used += FIELDS;
        *operators += qb_ops[op].blender;
    }
    if (f != stdin) fclose(f);
    return NULL;
}
static uint64_t name_of(const char *s) { uint64_t h = UINT64_C(14695981039346656037); for (; *s; s++) h = (h ^ (unsigned char)*s) * UINT64_C(1099511628211); return h; }

int main(int argc, char **argv) {
    if (argc < 3 || (strcmp(argv[1], "run") && strcmp(argv[1], "laws"))) {
        if (argc == 2 && !strcmp(argv[1], "laws")) { for (unsigned k = 0; k < qb_nops; k++) printf("%s %u\n", qb_ops[k].name, qb_ops[k].given); return 0; }
        fprintf(stderr, "qblender run PROGRAM [--read REGISTER FIRST COUNT]... [--back]\nqblender laws\n");
        return 2;
    }
    program p = {0};
    uint64_t operators = 0;
    const char *err = read_program(argv[2], &p, &operators);
    if (err) { fprintf(stderr, "qblender: %s\n", err); return 1; }
    M.nest = glean_nest_new();
    for (unsigned k = 0; k < qb_nworlds; k++) glean_nest_bind(qb_cursor[k](), M.nest);
    qr_clear(&M.page);
    pbit_init(1, 51);
    size_t out = 0, back = 0;
    if ((err = feed(&p, 0, &out))) { fprintf(stderr, "qblender: %s\n", err); return 1; }
    uint64_t reached, laid;
    glean_nest_measure(M.nest, &reached, &laid);
    const uint64_t kept = glean_nest_kept(M.nest), bytes = glean_nest_bytes(M.nest);
    printf("out: %zu instructions, %" PRIu64 " of them operators, clock %" PRIu64 ", root %016" PRIx64 ", %" PRIu64 " halves asked for, %" PRIu64 " kept in %" PRIu64 " bytes, %" PRIu64 " of them history\n",
           p.used / FIELDS, operators, qr_read(&M.page, CLOCK), qr_read(&M.page, ROOT), laid, kept, bytes, kept - reached);
    int wants_back = 0;
    for (int i = 3; i < argc; i++) {
        if (!strcmp(argv[i], "--back")) wants_back = 1;
        else if (!strcmp(argv[i], "--read") && i + 3 < argc) {
            const uint64_t name = name_of(argv[i + 1]), first = strtoull(argv[i + 2], NULL, 0), count = strtoull(argv[i + 3], NULL, 0);
            printf("%s %" PRIu64 ":", argv[i + 1], first);
            for (uint64_t k = 0; k < count; k++) printf(" %" PRIx64, glean_nest_get(qb_cursor[0](), name, first + k));
            printf("\n");
            i += 3;
        } else { fprintf(stderr, "qblender: %s is not understood\n", argv[i]); return 2; }
    }
    if (wants_back) {
        if ((err = feed(&p, 1, &back))) { fprintf(stderr, "qblender: %s\n", err); return 1; }
        int whole = back == out && qr_intact(&M.page) && !standing() && !glean_nest_kept(M.nest) && !M.cursor.root[0] && !M.cursor.clock[0];
        for (unsigned i = 0; i < 128; i++) whole &= !qr_read(&M.page, i);
        printf("back: %zu instructions out and back, the root, the clock and the page %s, %" PRIu64 " halves kept, %zu words through a bank of %u bytes and a page of %zu\n",
               p.used / FIELDS, whole ? "returned" : "LOST", glean_nest_kept(M.nest), out + back, (unsigned)pbit_resident_slab_bytes(), sizeof M.page);
        if (!whole) return 1;
    }
    glean_nest_end(M.nest);
    free(p.word);
    return 0;
}
