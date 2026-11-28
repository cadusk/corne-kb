#pragma once

// Same timing as the Kinesis keymap
#define TAPPING_TERM 180
// Tap then hold within this window auto-repeats the tap (needed for held Backspace on NUM_BSP)
#define QUICK_TAP_TERM 180

#define COMBO_TERM 50

// Keep the RGB Matrix effect list short: the Pro Micro (ATmega32u4) has ~28 KB of flash
#define ENABLE_RGB_MATRIX_BREATHING
#define ENABLE_RGB_MATRIX_CYCLE_LEFT_RIGHT
#define RGB_MATRIX_SLEEP
