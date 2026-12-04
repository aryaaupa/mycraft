# Sandbox checkout

1. TIMG12 samples ADC and GPIO at nominal 30 Hz; two consecutive readings debounce switches; ready flags new input.
2. Volatile forces shared accesses. Main briefly masks interrupts to copy and clear the mailbox; missed frames can coalesce inputs.
3. ADC below 1450 moves left, above 2650 right, otherwise stop. Validate thresholds and bandwidth below 15 Hz.
4. FSM: menu selects language, help explains controls, play updates world, ending offers replay.
5. world[y][x] is a tile ID; mining replaces it with AIR and increments stock. Building consumes stock and checks overlap. Bottom row cannot be mined.
6. Pixel coordinates divided by 8 identify tiles; blocked checks four corners. Integer vertical velocity increases each tick and collision stops movement.
7. Camera selects 16 of 64 columns and advances eight columns near an edge. Cache stores previous tile IDs. Old sprite rectangles are restored from the world before drawing new sprites.
8. Pixel font uses five bits per row and seven rows; loops draw rectangles.
9. Sound_Start selects PCM pointer/count; SysTick sends one sample per interrupt, then returns to DAC midscale. PRIMASK preserves prior interrupt state.
10. DAC toggles PB0–4 only, D1 uses PB13 during mining/building and D2 uses PA31 for night/damage; mode 3 tests both. Do not reset GPIO after other drivers configure it.

## Board checklist
Compile with TI CCS; confirm LCD colors and panel tab; ADC 0–4095; each button bit; both external LEDs; sound; game mode 5. Walk, jump, mine sideways and vertically, build, craft, scroll, replay, check both languages. Measure timer/audio rates and missed frames; record video. Hardware and target build remain unverified. Review AI attribution with TA.
