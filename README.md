# MYCRAFT — Sandbox Edition

An AI-assisted 2D block sandbox for MSPM0G3507 and ST7735 128x160 LCD, dedicated to Muchi. Uses the existing Lab 9 CCS project; the old ZIP and preview image are historical, not current firmware.

## Install
Replace Lab9Main.c, Sound.c, Sound.h, LED.c, LED.h and add CozySounds.h. Use supplied DAC5.c in ../inc (one compiled copy). Preserve working course ADC1, Switch, Clock, LaunchPad, Timer and ST7735 drivers. Default MYCRAFT_TEST_MODE=5; 0–4 are ADC, screen, art, switches and audio tests. LCD tab selection may need adjustment.

## Play
At boot release all buttons, then follow the four button calibration prompts (UP, DOWN, MINE, BUILD), holding and releasing each physical button. If a button is not detected, calibration times out and uses the default map. PB18 slider moves; hold UP to jump; DOWN cycles stocked materials; MINE breaks the highlighted adjacent block; BUILD places a block. Hold UP or DOWN while mining/building to aim above/below. Hold MINE or BUILD to repeat. Press MINE and BUILD together to craft four planks from one wood. Collect five gems to reveal the ending. English/Spanish selection at startup. World is editable 64x18 tiles. Bottom row protected.

## Verify
Run python3 tests/run.py on a computer with GCC. These host tests mock hardware; they do not validate TI compilation, SPI timing, electrical wiring or ADC reliability. Run diagnostics 0–4 separately on the board before final gameplay. Inspect MyCraft_MissedFrames. See COURSE_MAP.md and CHECKOUT_GUIDE.md. Previous preview script and ZIP are obsolete.

## Attribution
Sandbox code generated with OpenAI ChatGPT, December 2026, using existing repository and course APIs. Follow instructor policy on AI assistance and sharing graded code. Target build and hardware checkout remain unverified.
