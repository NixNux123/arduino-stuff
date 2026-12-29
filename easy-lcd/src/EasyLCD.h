#ifndef EASYLCD_H
#define EASYLCD_H

#include <Arduino.h>
#include <LiquidCrystal_PCF8574.h>
#include <Wire.h>

class EasyLCD {
public:
    /**
     * @brief Constructor for EasyLCD.
     * 
     * @param address I2C address of the LCD (default: 0x27).
     * @param backlight Backlight intensity (0-255, default: 255).
     */
    explicit EasyLCD(uint8_t address = 0x27, uint8_t backlight = 255);

    /**
     * @brief Initializes the LCD and Wire library.
     * 
     * @param cols Number of columns (default: 16).
     * @param rows Number of rows (default: 2).
     */
    void setup(uint8_t cols = 16, uint8_t rows = 2);

    /**
     * @brief Prints a string to the LCD at a specific position.
     * 
     * @param line The line number (0-based).
     * @param text The text to print.
     * @param col The column number (0-based, default: 0).
     * @param clear Whether to clear the line before printing (default: false).
     */
    void print(uint8_t line, const String& text, uint8_t col = 0, const bool clear = false);
    
    /**
     * @brief Prints an integer to the LCD at a specific position.
     * 
     * @param line The line number (0-based).
     * @param value The integer value to print.
     * @param col The column number (0-based, default: 0).
     * @param clear Whether to clear the line before printing (default: false).
     */
    void print(uint8_t line, int value, uint8_t col = 0, const bool clear = false);

    /**
     * @brief Renders a bar graph on the second line (row 1).
     *
     * @param value Number of filled blocks (0-16).
     * @param line The line number (0-based, default: 0).
     */
    void bar(int value, uint8_t line = 0);

    /**
     * @brief Maps a value to the bar graph range and renders it.
     *
     * @param currentValue The current value.
     * @param maxValue The maximum possible value (corresponds to full bar).
     * @param line The line number (0-based, default: 0).
     */
    void barFromValue(int currentValue, int maxValue, uint8_t line = 0);

    /**
     * @brief Clears the LCD display.
     */
    void clear();

    /**
     * @brief Gets the underlying LiquidCrystal_PCF8574 object.
     *
     * @return Reference to the LCD object.
     */
    LiquidCrystal_PCF8574& getLCD();

private:
    LiquidCrystal_PCF8574 _lcd{};
    uint8_t _backlight;
    uint8_t _cols = 16;
    uint8_t _rows = 2;
};

#endif