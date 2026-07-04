// install
//  sudo raspi-config
// Interface Options
// → I2C
// → Enable
// LCD Check
// sudo i2cdetect -y 1 if see 27. the adress is 0x27
// Libraly
// git clone https://github.com/the-raspberry-pi-guy/lcd.git
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>

#include "lcd1602.h"

int main()
{
    LCD1602 lcd(0x27);

    lcd.init();

    srand(time(nullptr));

    while (true)
    {
        std::string text[] = {
            "Hello SAE",
            "c++",
            "Rust",
            "C#"};

        int index = rand % 4;

        lcd.clear();

        lcd.setCursor(0, 0);
        lcd.print(text[index]);

        lcd.setCursor(0, 1);
        lcd.print("Random");

        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
    return 0,
}