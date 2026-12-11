# Changelog

## 2.0.0 (2026)

- Renamed the repository from `STM32F4_VoiceControlled_MorseCode_Transmitter` to
  `stm32-morse-transmitter`.
- New hardware-independent encoder (`Core/Src/morse.c`, `Core/Inc/morse.h`) with
  ITU-R M.1677-1 timing, letters, digits and punctuation.
- `main.c` drives the green LED from the encoder; the message, unit length and
  pauses are compile-time settings.
- Host unit tests, a `make` build with the GNU Arm toolchain, and CI.
- Removed the `Debug/` build output from the repository.

## 1.0.0 (2023)

- First version: letters A to Z, a dot shown as LED off and a dash as LED on,
  and a red LED at the end of the message. Demo video:
  https://youtu.be/aDiDqabtmXc
