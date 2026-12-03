# MYCRAFT — Sandbox Edition

An AI-assisted 2D block sandbox for MSPM0G3507 and ST7735 128x160 LCD, dedicated to Muchi. Uses the existing Lab 9 CCS project; the old ZIP and preview image are historical, not current firmware.

## Install
Replace Lab9Main.c, Sound.c, Sound.h, LED.c, LED.h and add CozySounds.h. Use supplied DAC5.c in ../inc (one compiled copy). Preserve working course ADC1, Switch, Clock, LaunchPad, Timer and ST7735 drivers. Default MYCRAFT_TEST_MODE=5; 0–4 are ADC, screen, art, switches and audio tests. LCD tab selection may need adjustment.

## Play
PB18 slider moves; UP jumps; DOWN selects material; MINE breaks blocks; BUILD places blocks. Hold UP or DOWN then press MINE/BUILD to target above/below. Press MINE and BUILD together to craft four planks from one wood. UP+DOWN+BUILD reveals the secret ending. English/Spanish selection at startup. World is editable 64x18 tiles. Bottom row protected.

## Verify
Run python3 tests/run.py on a computer with GCC. These host tests mock hardware; they do not validate TI compilation, SPI timing, electrical wiring or ADC reliability. Run diagnostics 0–4 separately on the board before final gameplay. Inspect MyCraft_MissedFrames. See COURSE_MAP.md and CHECKOUT_GUIDE.md. Previous preview script and ZIP are obsolete.

## Attribution
Sandbox code generated with OpenAI ChatGPT, December 2026, using existing repository and course APIs. Follow instructor policy on AI assistance and sharing graded code. Target build and hardware checkout remain unverified.
