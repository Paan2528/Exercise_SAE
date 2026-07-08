#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <memory>
#include <stdexcept>
#include <string>
#include <array>
#include "LCD1602.h"

int checkButton27()
{
    std::array<char, 128> buffer;
    std::string result;

    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen("pinctrl get 27", "r"), pclose);
    if (!pipe)
        return 1;

    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr)
    {
        result += buffer.data();
    }

    if (result.find("lo") != std::string::npos)
    {
        return 0;
    }
    return 1;
}

int main()
{
    LCD1602 lcd(0x27);
    lcd.init();

    srand(time(nullptr));

    std::string text[] = {
        "Hello SAE",
        "C++",
        "Rust",
        "C#"};

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Press Button!");

    while (true)
    {
        if (checkButton27() == 0)
        {
            int index = rand() % 4;

            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print(text[index]);

            lcd.setCursor(0, 1);
            lcd.print("Random!");

            std::this_thread::sleep_for(std::chrono::milliseconds(300));
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }

    return 0;
}