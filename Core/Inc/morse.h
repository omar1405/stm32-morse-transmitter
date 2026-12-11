/* SPDX-License-Identifier: MIT
 * morse.h - hardware-independent International Morse Code encoder.
 *
 * The encoder turns a text string into a sequence of timed key-down /
 * key-up intervals measured in "units" (ITU-R M.1677-1):
 *     dot = 1 unit on, dash = 3 units on,
 *     gap inside a character = 1 unit off,
 *     gap between characters = 3 units off,
 *     gap between words      = 7 units off.
 * The caller supplies a callback that drives the LED (or anything else) for
 * each interval, so the same code runs on the STM32 and in host unit tests.
 *
 * Author: Omar Elsayed. First version 2023 (UTM); revised 2026.
 */
#ifndef MORSE_H
#define MORSE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Called once per interval: on = 1 for key-down, 0 for key-up. */
typedef void (*morse_emit_fn)(void *ctx, int on, uint32_t units);

/* Returns the dot/dash pattern of c as a string such as ".-", or NULL if the
 * character has no Morse code. Letters are case-insensitive. */
const char *morse_pattern(char c);

/* Encodes text and calls emit for every interval. Unknown characters are
 * skipped; runs of spaces count as one word gap. Returns the total duration
 * in units (key-down + key-up), not counting a trailing gap. */
uint32_t morse_encode(const char *text, morse_emit_fn emit, void *ctx);

#ifdef __cplusplus
}
#endif

#endif /* MORSE_H */
