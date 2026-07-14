#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <memory>
#include <stdexcept>
#include <string>
#include <array>
#include <functional>
#include "LCD1602.h"

bool readButtonState(int pin)
{
    std::string command = "pinctrl get " + std::to_string(pin);
    FILE *pipe = popen(command.c_str(), "r");
    if (!pipe)
        return false;

    char buffer[128];
    std::string result = "";
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr)
    {
        result += buffer;
        if (result.find("lo") != std::string::npos)
        {
            return true;
        }
    }
    return false;
}
void checkButton17()
{
    if (readButtonState(17))
    {
        LCD1602 lcd(0x27);
        lcd.init();
        lcd.clear();
        lcd.setCursor(0, 1);
        lcd.print("Button pin 17");
        std::cout << "pin 17 is work!" << std::endl;
    }
}
void checkButton27()
{
    if (readButtonState(27))
    {
        LCD1602 lcd(0x27);
        lcd.init();
        lcd.clear();
        lcd.setCursor(0, 1);
        lcd.print("Button pin 17");
        std::cout << "pin 17 is work!" << std::endl;
    }
}
void checkButton(bool pressed, void (*callback)())
{
    if (pressed)
    {
        callback();
    }
}

int main()
{
    std::system("sudo pinctrl set 17 ip pu");
    std::system("sudo pinctrl set 27 ip pu");

    LCD1602 lcd(0x27);
    lcd.init();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Presse press the button");
    while (true)
    {
        bool button1 = readButtonState(17);
        bool button2 = readButtonState(27);

        checkButton(button1, &checkButton17);
        checkButton(button2, &checkButton27);
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
}