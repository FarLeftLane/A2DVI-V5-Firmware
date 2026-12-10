/*
MIT License

Copyright (c) 2021 Mark Aikens
Copyright (c) 2023 David Kuder
Copyright (c) 2024 Thorsten Brehm

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#pragma once

#include <stdint.h>

extern volatile uint32_t reset_counter;
extern volatile uint32_t bus_cycle_counter;
extern volatile uint32_t bus_overflow_counter;
extern volatile uint32_t frame_counter;
extern volatile uint32_t devicereg_counter;
extern volatile uint32_t devicemem_counter;
extern volatile uint32_t vblank_counter;

extern volatile uint16_t last_address_stack;
extern volatile uint16_t last_address_pc;
extern volatile uint16_t last_address_zp;
extern volatile uint32_t last_read_address;

extern          uint32_t boot_time;

#ifdef FEATURE_DEBUG_COUNTER
extern          uint32_t dbg_counter1;
extern          uint32_t dbg_counter2;
#endif

extern volatile uint8_t  cardslot;

#define MAX_ADDRESS (0x0000A000)            //  IIgs needs 0000-A000

extern uint8_t apple_memory[MAX_ADDRESS];
extern uint8_t aux_memory[MAX_ADDRESS];
extern uint8_t s_cached_scbs[200];
extern uint32_t s_cached_palettes[(200*(16*2))/4];     //  200 32-byte palettes

extern uint8_t status_line[4*40]; // 4 rows of 40 columns

extern volatile uint8_t jumpers;

extern volatile uint8_t *text_p1;
extern volatile uint8_t *text_p2;
extern volatile uint8_t *text_p3;
extern volatile uint8_t *text_p4;
extern volatile uint8_t *hgr_p1;
extern volatile uint8_t *hgr_p2;
extern volatile uint8_t *hgr_p3;
extern volatile uint8_t *hgr_p4;

/* Videx VideoTerm */
extern volatile uint8_t *videx_page;

extern volatile uint32_t soft_switches;
extern volatile uint32_t s_soft_switches_2;

extern volatile uint32_t internal_flags;

#define SOFTSW_TEXT_MODE      0x00000001ul
#define SOFTSW_MIX_MODE       0x00000002ul
#define SOFTSW_HIRES_MODE     0x00000004ul
#define SOFTSW_MODE_MASK      0x00000007ul

// Apple IIe/c/gs softswitches
#define SOFTSW_80STORE        0x00000008ul      //  C001, C000, C018

#define SOFTSW_INTCXROM       0x00000010ul      //  (0) NA INTCXROM Aligns with $C068 << SW_STATE_REGISTER_SHIFT
//                            0x00000020ul      //  (1) NA ROMBANK
//                            0x00000040ul      //  (2) NA LCBNK2
//                            0x00000080ul      //  (3) NA RDROM
#define SOFTSW_AUX_WRITE      0x00000100ul      //  (4) RAMWRT      C005, C004, C014
#define SOFTSW_AUX_READ       0x00000200ul      //  (5) RAMRD       C003, C002, C013
#define SOFTSW_PAGE_2         0x00000400ul      //  (6) PAGE2       C055, C054, C01C
#define SOFTSW_AUXZP          0x00000800ul      //  (7) ALTZP       C009, C008, C016

#define SOFTSW_SLOT3ROM       0x00001000ul
#define SOFTSW_80COL          0x00002000ul
#define SOFTSW_ALTCHAR        0x00004000ul
#define SOFTSW_DGR            0x00008000ul

#define SOFTSW_MONOCHROME     0x00010000ul      //  Aligns with $C029 SOFTSW_NEWVID_MASK << SOFTSW_NEWVID_SHIFT
//#define SOFTSW_LINEARIZE    0x00020000ul      //  Aligns with $C029 SOFTSW_NEWVID_MASK << SOFTSW_NEWVID_SHIFT
#define SOFTSW_SHGR           0x00040000ul      //  Aligns with $C029 SOFTSW_NEWVID_MASK << SOFTSW_NEWVID_SHIFT
#define SOFTSW_IOUDIS         0x00080000ul
// Video7-specific soft switches
#define SOFTSW_V7_MODE0       0x00000000ul
#define SOFTSW_V7_MODE1       0x00100000ul
#define SOFTSW_V7_MODE2       0x00200000ul
#define SOFTSW_V7_MODE3       0x00300000ul
// emulation-specific soft switches
#define SOFTSW_VIDEX_80COL    0x00400000ul
#define SOFTSW_MENU_ENABLE    0x00800000ul
#define SOFTSW_SHOW_SPLASH    0x01000000ul

//  Apple IIgs
#define SOFTSW_NEWVID_MASK    0xE0ul            //  b7-5 of $C029 (0x00070000)
#define SOFTSW_NEWVID_SHIFT   11

#define SW_STATE_REG_MASK     0x000000FFul      //  $C068
#define SW_STATE_REG_SHIFT    4

//  s_soft_switches_2
#define SOFTSW2_SHADOW_MASK   0x0000007Ful      //  b6-0 map to $C035
#define SOFTSW2_SHADOW_SHIFT  0


// internal config switches
#define IFLAGS_IIE_REGS       0x00000001ul
#define IFLAGS_IIGS_REGS      0x00000002ul
#define IFLAGS_DEBUG_LINES    0x00100000ul
//                            0x00200000ul
#define IFLAGS_FORCED_MONO    0x00400000ul
//                            0x00800000ul
#define IFLAGS_INTERP_DGR     0x01000000ul
#define IFLAGS_INTERP_DHGR    0x02000000ul
#define IFLAGS_VIDEO7         0x04000000ul
#define IFLAGS_PAL            0x08000000ul
#define IFLAGS_RAMWORKS       0x10000000ul
#define IFLAGS_TEST           0x20000000ul

// size of a single character set
#define CHARACTER_ROM_SIZE    2048

// charater ROM for US + local character set
extern uint8_t character_rom[2*CHARACTER_ROM_SIZE];
extern uint8_t custom_font_buffer[2*CHARACTER_ROM_SIZE];

extern uint8_t character_rom_videx_normal[CHARACTER_ROM_SIZE];  // videx uses 9lines/character, but still a 2KB video ROM
extern uint8_t character_rom_videx_inverse[CHARACTER_ROM_SIZE]; // videx uses 9lines/character, but still a 2KB video ROM

#define IS_IFLAG(FLAGS)             ((internal_flags & FLAGS)==FLAGS)
#define SET_IFLAG(condition, FLAGS) { if (condition) internal_flags |= FLAGS;else internal_flags &= ~FLAGS; }

#define IS_SOFTSWITCH(FLAGS)        ((soft_switches & FLAGS)==FLAGS)
