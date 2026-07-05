#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <gpiod.h> // ใช้การดึงผ่านฟังก์ชัน ctxless แบบ C Direct
#include "LCD1602.h"

int main()
{
    // ตั้งค่าหน้าจอ LCD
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

    // ลูปตรวจสอบการกดปุ่ม
    while (true)
    {
        // อ่านค่าขา 27 จาก gpiochip4 โดยตรง (คืนค่าเป็น 0 เมื่อเป็น lo และ 1 เมื่อเป็น hi)
        int val = gpiod_ctxless_get_value("gpiochip4", 27, false, "button_check");

        // ถ้าไม่เจอ gpiochip4 ให้ลองชิปเริ่มต้นระบบ (เลข 0)
        if (val < 0)
        {
            val = gpiod_ctxless_get_value("0", 27, false, "button_check");
        }

        // จากรูปของคุณ ตอนกดปุ่ม/แตะสาย สถานะคือ 'lo' ซึ่งฟังก์ชันจะส่งค่ากลับมาเป็น 0
        if (val == 0)
        {
            int index = rand() % 4;

            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print(text[index]);

            lcd.setCursor(0, 1);
            lcd.print("Random!");

            // หน่วงเวลา 300 มิลลิวินาที เพื่อไม่ให้สุ่มคำเบิ้ลรัวๆ
            std::this_thread::sleep_for(std::chrono::milliseconds(300));
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }

    return 0;
}