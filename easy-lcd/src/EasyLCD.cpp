#include "EasyLCD.h"

EasyLCD::EasyLCD(const uint8_t address, const uint8_t backlight)
    : _lcd(address), _backlight(backlight) {
}

void EasyLCD::setup(const uint8_t cols, const uint8_t rows) {
    _cols = cols;
    _rows = rows;
    Wire.begin();
    _lcd.begin(cols, rows);
    _lcd.setBacklight(_backlight);
}

void EasyLCD::print(const uint8_t line, const String& text, const uint8_t col, const bool clear) {
    if (clear) {
        _lcd.setCursor(0, line);
        _lcd.print("                    ");
    }
    _lcd.setCursor(col, line);
    _lcd.print(text);
}

void EasyLCD::print(const uint8_t line, const int value, const uint8_t col, const bool clear) {
    if (clear) {
        _lcd.setCursor(0, line);
        _lcd.print("                    ");
    }
    _lcd.setCursor(col, line);
    _lcd.print(value);
}

void EasyLCD::bar(int value, uint8_t line) {
    value = constrain(value, 0, _cols);

    _lcd.setCursor(0, line);
    for (int i = 0; i < _cols; i++) {
        if (i < value) {
            _lcd.write(255);
        } else {
            _lcd.print(" ");
        }
    }
}

void EasyLCD::barFromValue(const int currentValue, const int maxValue, uint8_t line) {
    const int barValue = map(currentValue, 0, maxValue, 0, _cols);
    bar(barValue, line); // Reuse the existing bar drawing logic
}

void EasyLCD::clear() {
    _lcd.clear();
}

LiquidCrystal_PCF8574& EasyLCD::getLCD() {
    return _lcd;
}