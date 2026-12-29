# EasyLCD

A wrapper around [LiquidCrystal_PCF8574](https://github.com/mathertel/LiquidCrystal_PCF8574) with some small helper functions.

## Features

- Simplified initialization
- Easier printing text and clearing the display
- Helper for printing a progress bar

## Usage

### Setup

Include the header and create an EasyLCD instance. The first parameter is the I²C port, the second the brightness of the backlight. (Default values: `0x27`, `255`).
Then call the setup function and first specify the number of columns/characters per line and secondly the number of lines. (Default values: `16`, `2`).

```c++
#include "EasyLCD.h"

// Use the default values
EasyLCD lcd;

// Overwrite the default values
// EasyLCD lcd(0x3F, 128);

void setup() {
    // Initialize with 16 columns and 2 rows
    lcd.setup(16, 2);
}
```

### Printing and clearing
Write to the display using the `print(LINE, DATA, START_COLUMN, CLEAR_LINE)` function. It supports `int` and `String&` (incl. string literals). You can also specify the line, starting column and whether the line should be cleared first. The start column and the clear line flag are optional and default to `0` and `false` respectively.
Clear the display using the `clear()` function.

```c++
// Print on line 0, col 0
lcd.print(0, "Hello World");

// Print an integer on line 1, starting at column 5
lcd.print(1, 42, 5);

// Clear line 0 (20 spaces) before printing
lcd.print(0, "Updated", 0, true);

// Clear the entire display
lcd.clear();
```

### Bar graphs
The wrapper includes helpers to print a progress bar onto the display. You can either specify the number of "filled" columns using the `bar(COLUMNS, LINE)` function or let the `barFromValue(VALUE, MAX_VALUE, LINE)` calculate the "filled" columns.

```c++
// 8 filled blocks on line 1
lcd.bar(8, 0);

// 75% mapped to display columns on line 1
int percentage = 75;
lcd.barFromValue(percentage, 100, 1);

// Sensor reading (0-1023) mapped to display columns on line 1
int sensorValue = analogRead(A0);
lcd.barFromValue(sensorValue, 1023, 1);
``` 

### Get the LiquidCrystal_PCF8574 object

You can get the LiquidCrystal_PCF8574 object with the `getLCD()` function, in case you need access to it.

```c++
LiquidCrystal_PCF8574& display = lcd.getLCD();
```

## Some details about internal workings

- Clearing a line just overwrites the line with 20 spaces (probably should adapt based on the width instead of being hardcoded, like the bar function...)
- The bar function takes the specified width into account
- The "filled" block/column is just the character code `255`
- The backlight is enabled when the `setup()` function is called, which calls `Wire.begin()` internally. It is not enabled when the EasyLCD object is created.