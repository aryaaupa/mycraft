# ECE419K concept map — sandbox

Public course references: [MSPM0 textbook](https://users.ece.utexas.edu/~valvano/mspm0/ebook/), [Chapter 9](https://users.ece.utexas.edu/~valvano/mspm0/ebook/Ch9_EmbeddedSystemDesign.htm), [lab sequence](https://users.ece.utexas.edu/~valvano/mspm0/labs.html). Verify exact semester lecture coverage with instructor. This is not official course code.

- Lab 2: GPIO masks, switches, LED registers.
- Lab 3: C arrays, loops, functions, integers. world[18][64] stores 1152 one-byte tile IDs; stock[8] stores inventory.
- Lab 4: MENU/HELP/PLAY/ENDING finite state machine.
- Lab 5: SysTick outputs 5-bit samples through DAC5_Out; pointer and remaining count.
- Lab 6: ST7735 pixel and rectangle graphics via inherited SPI driver.
- Lab 7: ADC1 PB18 and TIMG12 periodic input sampling at nominal 30 Hz. Slider thresholds select movement direction.
- Lab 8: foreground/background synchronization; volatile mailbox plus short interrupt masking, not a FIFO.
- Lab 9 / chapter 9: sprites, animation, collision and game integration.

Custom applications (not claimed as lecture examples): terrain generation, tile cache, scrolling viewport, pixel font, integer gravity, crafting, button chords and debounce counter. No heap, floating point, RTOS or framebuffer in game. Sound uses CMSIS PRIMASK save/restore; exact lecture coverage unverified. These are explainable applications of basic course concepts, not certification that every line was taught.

AI assistance: OpenAI ChatGPT generated the sandbox rewrite and audit in December 2026. Preserve inherited driver authorship; disclose assistance and verify section rules. Host tests are development tools, not firmware.
