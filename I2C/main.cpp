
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

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Hello SAE");

    return 0,
}