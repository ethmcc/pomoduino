#ifndef _POMODORO_H
#define _POMODORO_H

/*
 * We will use a special character set. The display will read:
 * Pomoduino! *2-wide tomato glyph*
 * ||||||||||||||||||| *bars remaining for timer*
 * 
 * The remaining time bar is accomplished by drawing in 
 * fully-filled block characters followed by a partially-filled
 * character
 * 
 * [||][||][||][||][||][||][\] 
 * (^ fully filled blocks) (^ partially-filled block) 
 * 
 */

// glyphs for left and right of our custom tomato graphic:
static byte TOMATO_LEFT[8] {
  B00011,
  B00111,
  B01001,
  B10000,
  B10000,
  B10000,
  B01000,
  B00111
};

static byte TOMATO_RIGHT[8] {
  B00000,
  B11100,
  B10010,
  B00001,
  B00001,
  B00001,
  B00010,
  B11100
};

// Glyphs for our progress bar counting down the pomodoro time remaining:

//  Five full columns of pixels
static byte FIVE_LINES[8] {
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111
};

//  Four full columns of pixels and one blank column
static byte FOUR_LINES[8] {
  B11110,
  B11110,
  B11110,
  B11110,
  B11110,
  B11110,
  B11110,
  B11110
};

//  etc ...
static byte THREE_LINES[8] {
  B11100,
  B11100,
  B11100,
  B11100,
  B11100,
  B11100,
  B11100,
  B11100,
};

static byte TWO_LINES[8] {
  B11000,
  B11000,
  B11000,
  B11000,
  B11000,
  B11000,
  B11000,
  B11000,
};

static byte ONE_LINES[8] {
  B10000,
  B10000,
  B10000,
  B10000,
  B10000,
  B10000,
  B10000,
  B10000
};

//  This will produce the same character as a blank, but 
//  for convenience we'll still define it
static byte ZERO_LINES[8] {
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000
};

#endif //_POMODORO_H
