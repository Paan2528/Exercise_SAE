#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <vector>

#include "lcd1602.h"
#define BUTTON_GPIO 17

int main()
{
    LCD1602 lcd(0x27);

    lcd.init();

    srand(time(nullptr));

    gpiod_chip *chip = gpiod_chip_open_by_name("gpiochip4");
    gpiod_line *button = gpiod_chip_get_line(chip, BUTTON_GPIO);

    gpiod_line_request_input(button, "button");

    std::vector<std::string> text = {
        "Hello SAE",
        "c++",
        "Rust",
        "C#"};

    int index = 0;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(text[index]);

    while (true)
    {
        int value = gpiod_line_get_value(button);

        if (value == 0)
        { // 1 do not press the button, 0 do press the button
            index = rand() % text.size();

            lcd.clear();

            lcd.setCursor(0, 0);
            lcd.print(text[index]);
        }
    }

    gpio_line_release(button);
    gpiod_chip_close(chip);
    return 0,
}

// g++ main.cpp -o lcd_button -lgpiod