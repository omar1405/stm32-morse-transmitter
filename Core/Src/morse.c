/* SPDX-License-Identifier: MIT
 * morse.c - hardware-independent International Morse Code encoder.
 * See morse.h for the timing rules.
 */
#include "morse.h"

/* Patterns for 'A'..'Z' and '0'..'9' (ITU-R M.1677-1). */
static const char *const LETTERS[26] = {
    ".-",   "-...", "-.-.", "-..",  ".",    "..-.", "--.",  "....", "..",
    ".---", "-.-",  ".-..", "--",   "-.",   "---",  ".--.", "--.-", ".-.",
    "...",  "-",    "..-",  "...-", ".--",  "-..-", "-.--", "--.."
};
static const char *const DIGITS[10] = {
    "-----", ".----", "..---", "...--", "....-",
    ".....", "-....", "--...", "---..", "----."
};

struct punct { char c; const char *p; };
static const struct punct PUNCT[] = {
    {'.', ".-.-.-"}, {',', "--..--"}, {'?', "..--.."}, {'\'', ".----."},
    {'!', "-.-.--"}, {'/', "-..-."},  {'(', "-.--."},  {')', "-.--.-"},
    {'&', ".-..."},  {':', "---..."}, {';', "-.-.-."}, {'=', "-...-"},
    {'+', ".-.-."},  {'-', "-....-"}, {'_', "..--.-"}, {'"', ".-..-."},
    {'@', ".--.-."},
};

const char *morse_pattern(char c)
{
    size_t i;
    if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
    if (c >= 'A' && c <= 'Z') return LETTERS[c - 'A'];
    if (c >= '0' && c <= '9') return DIGITS[c - '0'];
    for (i = 0; i < sizeof PUNCT / sizeof PUNCT[0]; i++)
        if (PUNCT[i].c == c) return PUNCT[i].p;
    return NULL;
}

uint32_t morse_encode(const char *text, morse_emit_fn emit, void *ctx)
{
    uint32_t total = 0;
    uint32_t pending_gap = 0;     /* key-up units owed before the next element */
    int started = 0;

    for (; text && *text; text++) {
        const char *p;
        if (*text == ' ') {
            if (started) pending_gap = 7;          /* word gap */
            continue;
        }
        p = morse_pattern(*text);
        if (!p) continue;                          /* no code: skip it */
        for (; *p; p++) {
            if (pending_gap) {
                emit(ctx, 0, pending_gap);
                total += pending_gap;
            }
            {
                uint32_t on = (*p == '-') ? 3u : 1u;
                emit(ctx, 1, on);
                total += on;
            }
            pending_gap = 1;                       /* gap inside a character */
            started = 1;
        }
        pending_gap = 3;                           /* gap between characters */
    }
    return total;
}
