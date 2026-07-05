#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <gpiod.h>
#include "LCD1602.h"

int main()
{
    // 1. เปิดการเชื่อมต่อชิป GPIO ของ Raspberry Pi 5
    struct gpiod_chip *chip = gpiod_chip_open_by_name("gpiochip4");
    if (!chip)
    {
        chip = gpiod_chip_open_by_number(0);
    }

    if (!chip)
    {
        std::cerr << "Cannot open GPIO chip!" << std::endl;
        return -1;
    }

    // 2. ตั้งค่าขาพินหมายเลข 17
    struct gpiod_line *line = gpiod_chip_get_line(chip, 17);
    if (!line)
    {
        std::cerr << "Cannot get GPIO line 17!" << std::endl;
        gpiod_chip_close(chip);
        return -1;
    }

    // 3. กำหนดให้เป็นพินอ่านค่า (Input)
    if (gpiod_line_request_input(line, "button_lcd") < 0)
    {
        std::cerr << "Request input failed!" << std::endl;
        gpiod_chip_close(chip);
        return -1;
    }

    // 4. ตั้งค่าหน้าจอ LCD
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

    // 5. ลูปตรวจสอบการกดปุ่ม
    while (true)
    {
        int val = gpiod_line_get_value(line); // อ่านสัญญานจากปุ่ม

        if (val == 0) // ถ้า val เป็น 0 แปลว่าปุ่มถูกกดลงดิน (GND)
        {
            int index = rand() % 4;

            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print(text[index]);

            lcd.setCursor(0, 1);
            lcd.print("Random!");

            // หน่วงเวลา 300 มิลลิวินาที กันสุ่มเบิ้ลตอนกดแช่
            std::this_thread::sleep_for(std::chrono::milliseconds(300));
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }

    gpiod_line_release(line);
    gpiod_chip_close(chip);
    return 0;
}