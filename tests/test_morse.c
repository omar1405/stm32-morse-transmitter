/* Host unit tests for morse.c: build with `make -C tests` (gcc or clang). */
#include <stdio.h>
#include <string.h>
#include "morse.h"

static int failures = 0;
#define CHECK(cond) do { if (!(cond)) { failures++; \
    printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); } } while (0)

/* Records intervals as a compact string: '=' per key-down unit, '_' per key-up unit. */
struct rec { char buf[1024]; size_t n; };
static void record(void *ctx, int on, uint32_t units)
{
    struct rec *r = (struct rec *)ctx;
    while (units-- && r->n + 1 < sizeof r->buf) r->buf[r->n++] = on ? '=' : '_';
    r->buf[r->n] = '\0';
}
static const char *encode(const char *text, uint32_t *total)
{
    static struct rec r;
    memset(&r, 0, sizeof r);
    *total = morse_encode(text, record, &r);
    return r.buf;
}

int main(void)
{
    uint32_t t;

    /* patterns */
    CHECK(strcmp(morse_pattern('A'), ".-") == 0);
    CHECK(strcmp(morse_pattern('a'), ".-") == 0);
    CHECK(strcmp(morse_pattern('Q'), "--.-") == 0);
    CHECK(strcmp(morse_pattern('0'), "-----") == 0);
    CHECK(strcmp(morse_pattern('9'), "----.") == 0);
    CHECK(strcmp(morse_pattern('?'), "..--..") == 0);
    CHECK(morse_pattern('#') == NULL);

    /* timing: E = 1 unit, T = 3 units */
    CHECK(strcmp(encode("E", &t), "=") == 0 && t == 1);
    CHECK(strcmp(encode("T", &t), "===") == 0 && t == 3);
    /* A = dot, 1-unit gap, dash */
    CHECK(strcmp(encode("A", &t), "=_===") == 0 && t == 5);
    /* letter gap = 3 units */
    CHECK(strcmp(encode("EE", &t), "=___=") == 0 && t == 5);
    /* word gap = 7 units, repeated / leading / trailing spaces collapse */
    CHECK(strcmp(encode("E E", &t), "=_______=") == 0 && t == 9);
    CHECK(strcmp(encode("  E   E  ", &t), "=_______=") == 0);
    /* unknown characters are skipped */
    CHECK(strcmp(encode("E#E", &t), "=___=") == 0);
    /* "PARIS " is the standard 50-unit word; without the trailing gap: 43 */
    encode("PARIS", &t);
    CHECK(t == 43);
    /* OMAR, the message of the demo video */
    CHECK(strcmp(encode("OMAR", &t),
                 "===_===_===___===_===___=_===___=_===_=") == 0);

    if (failures == 0) printf("PASS: all morse tests\n");
    return failures ? 1 : 0;
}
