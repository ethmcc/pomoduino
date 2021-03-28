/**
 * Pomoduino Timer
 * Author: Ethan McCarthy
 * 
 * A pomodoro timer for Arduino microcontrollers
 * Uses a standard 16-pin LCD module
 * 
 * **********************************
 * Description:
 * **********************************
 * The Pomodoro time-management technique uses sets of four "Pomodoro" 
 * work intervals, so-named after the tomato-shaped kitchen timer used 
 * by its inventor, Francesco Cirillo. 
 * 
 * Each "Pomodoro" is a 25-minute period of uninterrupted work, between 
 * which a short break is taken (3-5 minutes). 
 * 
 * After completing four consecutive Pomodoros, a longer break is taken 
 * (15-30 minutes).
 * 
 * The breaks are real breaks: don't stare at the clock or time them 
 * rigidly (Pomoduino won't!). Just try to be responsible and come back 
 * to finish your set.
 * 
 * 
 * This Pomoduino Clock keeps track of your completed Pomodoros on the LC 
 * display with a cute, custom tomato glyph. After each work period, you'll 
 * be notified to take a break with a short chime.
 * 
 * When you're done with your break, come back and press the button 
 * to start another Pomodoro. 
 * 
 * While a Pomodoro is running, you can't pause the timer. If you find that 
 * you've been too distracted, you can press the button to start the timer 
 * again from full.
 * 
 * After you complete four Pomodoros, you'll be notified to take a longer 
 * break with a longer chime.
 * 
 * When you come back from your long break, you can press the button and 
 * Pomoduino will reset so you can start working on your next set of 
 * Pomodoros whenever you're ready!
 *
 *
 ***********************************************
 * Hardware setup:
 ***********************************************
 *
 * This project uses a Standard 16-pin LC display compatible with the 
 * Hitachi HD44780 driver. 
  
   The circuit also requires a potentiometer for contrast control on the LCD. 
       (If text is not visible on the LC display, adjust 
        the potentiometer by twisting the knob.)
  
   For controls, we use a momentary switch.
  
   For audible alert, we use an active piezo buzzer.
  
   Circuit:
       * LCD Module:
       *  LCD RS pin to digital pin 7
       *  LCD Enable pin to digital pin 8
       *  LCD D4 pin to digital pin 9
       *  LCD D5 pin to digital pin 10
       *  LCD D6 pin to digital pin 11
       *  LCD D7 pin to digital pin 12
       *  LCD R/W pin to ground
       *  LCD VSS pin to ground
       *  LCD VDD pin to 5V
       *  LCD backlight A to 5V and K to GND for a module with built-in current limiting
       * 10KOhm potentiometer:
       *  ends to +5V and ground
       *  wiper to LCD VO pin (pin 3)
       * Momentary switch:
       *  one end to ground
       *  other end to digital pin 2
       * Active piezo buzzer
       *  one end to ground
       *  other end to digital pin 3
 */

// Includes
#include <LiquidCrystal.h> // Arduino/Adafruit Liquid Crystal library
#include "Pomodoro.h" // Custom characters for the LCD

// LCD library is initialized with these pin numbers
const char rs = 7, en = 8, d4 = 9, d5 = 10, d6 = 11, d7 = 12;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// Push button and buzzer pin numbers
const char push_button_pin = 2; // Hardware interrupt pin needed
const char buzzer_pin = 3;

// Pomodoro time is measured in milliseconds
const unsigned long pomodoro_minutes = 5;
const unsigned long pomodoro_millis = pomodoro_minutes * 60000UL;

// There are five columns of pixels per character, with sixteen 
// characters per line of the LCD
const char char_columns = 5;
const char line_chars = 16;
const char line_columns = char_columns * line_chars;

// Whole-minute intervals divide evenly into 80 display columns.
const unsigned long millis_per_column = pomodoro_millis / line_columns;
unsigned long start_time = 0;
unsigned long last_refresh = 0;

// Set up booleans to track if the clock is running 
bool clock_running = false;

// Set up count for number of completed Pomodoros
char completed_pomodoros = 0;

// Boolean to keep track of if the button has been pressed
//  we access this though hardware interrupts, so declare volatile 
volatile bool button_pressed = false;

// Refresh twice per display column so the bar follows the countdown.
const unsigned long refresh_period = millis_per_column / 2;

/**
 * Runs when Arduino boots up
 */
void setup() {
  // Set up the button and buzzer pins
  pinMode(push_button_pin, INPUT_PULLUP);
  pinMode(buzzer_pin, OUTPUT);

  // Arduino provides pull*up* resistors only, so our switch is
  //  connected to ground and we watch for a low signal
  attachInterrupt(digitalPinToInterrupt(push_button_pin), button_press_interrupt, FALLING);
  
  lcd.begin(line_chars, 2);

  // Program the custom characters after initializing the display.
  lcd.createChar(6, TOMATO_LEFT);
  lcd.createChar(7, TOMATO_RIGHT);
  //    ... and progress bar blocks
  lcd.createChar(0, ZERO_LINES);
  lcd.createChar(1, ONE_LINES);
  lcd.createChar(2, TWO_LINES);
  lcd.createChar(3, THREE_LINES);
  lcd.createChar(4, FOUR_LINES);
  lcd.createChar(5, FIVE_LINES);

  print_pomodoro_line();
  print_new_set_line();
}

/**
 * Runs repeatedly while Arduino is on
 */
void loop() {
  // Handle button presses
  if (button_pressed) {
    handle_button_press();
  }

  if (!clock_running) {
    return;
  }

  const unsigned long now = millis();
  // Unsigned subtraction keeps elapsed time valid across millis() rollover.
  const unsigned long elapsed = now - start_time;
  if (elapsed >= pomodoro_millis) {
    handle_time_up();
  } else if (now - last_refresh >= refresh_period) {
    print_clock_line(pomodoro_millis - elapsed);
    last_refresh = now;
  }
}

void handle_time_up() {
  completed_pomodoros++;
  clock_running = false;
  print_pomodoro_line();
  print_break_time_line();
  alert_buzz(completed_pomodoros >= 4 ? 5 : 3);
}

void print_clock_line(unsigned long remaining_millis) {
  // Round up so the first column stays visible for its full time slice.
  const unsigned long columns = (remaining_millis + millis_per_column - 1) / millis_per_column;
  const byte full_cells = columns / char_columns;
  const byte partial_columns = columns % char_columns;

  lcd.setCursor(0, 1);
  for (byte cell = 0; cell < line_chars; cell++) {
    if (cell < full_cells) {
      lcd.write(byte(5));
    } else if (cell == full_cells && partial_columns != 0) {
      lcd.write(partial_columns);
    } else {
      lcd.print(' ');
    }
  }
}

/*
 * Beeps the buzzer on the `buzzer_pin` pin `times` many times
 */
void alert_buzz(int times) {
  for (int i = 0; i < times; i++) {
      digitalWrite(buzzer_pin, HIGH);
      delay(64);
      digitalWrite(buzzer_pin, LOW);
      delay(64);
  }
}

/*
  Prints pomodoro glyphs on the LCD to indicate the number of 
  completed pomodoro intervals
 */
void print_pomodoro_line() {
  lcd.setCursor(0,0);
  lcd.print("Pomodoro");
  // Draw the completed pomodoros
  for (int i = 0; i < completed_pomodoros; i++) {
    lcd.write(byte(6));
    lcd.write(byte(7));
  }
  // Clear the remainder of the line
  for (int i = 0; i < 8 - 2 * completed_pomodoros; i++) {
    lcd.print(' ');
  }
}

/*
 Prints the appropriate break-time line, depending on number 
 of completed pomodoros
*/
void print_break_time_line() {
  lcd.setCursor(0, 1);
  if (completed_pomodoros < 4) {
    lcd.print("Short break!    "); 
  } else {
    lcd.print("Long break!    ");
  }
}

/* 
  Prints the instruction line displayed to the user 
  when the Pomodoro clock is reset 
*/
void print_new_set_line() {
  lcd.setCursor(0, 1);
  lcd.print("Push to start  ");
}

/*
 ISR doorbell for reporting a button press
*/
void button_press_interrupt() {
  button_pressed = true;
}

/*
 Calls the appropriate routines for responding to a button press
*/
void handle_button_press() {
  // Check if we've completed four sets of pomodoros
  if (completed_pomodoros >= 4) {
    //  reset everything for a new set of pomodoros
    completed_pomodoros = 0;
    print_pomodoro_line();
    print_new_set_line();
    
    // Debounce the button press
    delay(1200);
  }
  // Otherwise we're trying to start or reset the timer
  else {
    print_pomodoro_line();
    start_time = millis();
    last_refresh = start_time;
    clock_running = true;
    print_clock_line(pomodoro_millis);
  }

  // Reset the button_pressed variable to false
  button_pressed = false;
}
