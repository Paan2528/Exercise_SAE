#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <fstream>
#include "LCD1602.h"

// ฟังก์ชันสำหรับตั้งค่าและอ่านค่า GPIO (ขา 17)
void setupGPIO()
{

    std::ofstream exportFile("/sys/class/gpio/export");
    exportFile << "17";
    exportFile.close();

    //  (input)
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::ofstream dirFile("/sys/class/gpio/gpio17/direction");
    dirFile << "in";
    dirFile.close();
}

int readButton()
{
    std::ifstream valueFile("/sys/class/gpio/gpio17/value");
    int value = 1;
    valueFile >> value;
    valueFile.close();
    return value;
}

int main()
{
    setupGPIO();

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

        if (readButton() == 0)
        {
            int index = rand() % 4;

            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print(text[index]);

            lcd.setCursor(0, 1);
            lcd.print("Random!");

            std::this_thread::sleep_for(std::chrono::milliseconds(300));
        }
    }

    return 0;
}