# MYCRAFT — Sandbox Edition

An AI-assisted 2D block sandbox for MSPM0G3507 and ST7735 128x160 LCD, dedicated to Muchi. Uses the existing Lab 9 CCS project; the old ZIP and preview image are historical, not current firmware.

## Install
Replace Lab9Main.c, Sound.c, Sound.h, LED.c, LED.h and add CozySounds.h. Use supplied DAC5.c in ../inc (one compiled copy). Preserve working course ADC1, Switch, Clock, LaunchPad, Timer and ST7735 drivers. Default MYCRAFT_TEST_MODE=5; 0–4 are ADC, screen, art, switches and audio tests. LCD tab selection may need adjustment.

## Play
Release all buttons at boot; the menu opens directly. Define MYCRAFT_CALIBRATE if physical button mapping needs calibration. PB18 slider moves; tap and release UP to jump; tap and release DOWN to cycle stocked materials. Hold UP or DOWN while mining/building to aim above/below without triggering a jump or material change. MINE breaks the highlighted adjacent block; BUILD places a block. Hold MINE or BUILD to repeat; both together craft four planks from one wood. Collect five gems to reveal the ending. D1 (PB13) indicates mining/building activity; D2 (PA31) lights at night and flashes after damage. English/Spanish selection at startup. World is editable 64x18 tiles. Bottom row protected.

## Verify
Run python3 tests/run.py on a computer with GCC. These host tests mock hardware; they do not validate TI compilation, SPI timing, electrical wiring or ADC reliability. Run diagnostics 0–4 separately on the board before final gameplay. Inspect MyCraft_MissedFrames. See COURSE_MAP.md and CHECKOUT_GUIDE.md. Previous preview script and ZIP are obsolete.

## Attribution
Sandbox code generated with OpenAI ChatGPT, December 2026, using existing repository and course APIs. Follow instructor policy on AI assistance and sharing graded code. Target build and hardware checkout remain unverified.
