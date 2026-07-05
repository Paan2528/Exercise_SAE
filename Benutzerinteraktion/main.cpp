#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <gpiod.hpp> // ใช้ .hpp ของ C++ เลย จะง่ายกว่ามากครับ
#include "LCD1602.h"

int main()
{
    // 1. ตั้งค่าขาปุ่มกด (GPIO 17) แบบเวอร์ชันใหม่
    // ดึงชิปควบคุม (บน Pi 5 ใช้ /dev/gpiochip4)
    auto request = gpiod::request_config();
    auto line_cfg = gpiod::line_config();

    // ตั้งค่าพิน 17 ให้เป็น Input และเปิด Pull-up ภายในจากโค้ดได้เลย!
    auto settings = gpiod::line_settings()
                        .set_direction(gpiod::line::direction::INPUT)
                        .set_bias(gpiod::line::bias::PULL_UP);

    line_cfg.add_line_settings(17, settings);

    // เปิดใช้งานพินผ่านชิป gpiochip4
    auto line_req = gpiod::chip_open("/dev/gpiochip4")
                        .prepare_request(request, line_cfg);

    // 2. ตั้งค่าหน้าจอ LCD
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

    // 3. ลูปตรวจสอบการกดปุ่ม
    while (true)
    {
        // อ่านค่าจากพิน 17 (เวอร์ชันใหม่ใช้ .get_value ได้เลย)
        auto val = line_req.get_value(17);

        // สถานะ ACTIVE_LOW: ถ้ากดปุ่ม ค่าจะเป็น gpiod::line::value::ACTIVE (หรือเทียบเท่า 0)
        if (val == gpiod::line::value::INACTIVE) // สำหรับ Pull-up ตอนกดจะเป็น INACTIVE/0
        {
            int index = rand() % 4;

            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print(text[index]);

            lcd.setCursor(0, 1);
            lcd.print("Random!");

            // หน่วงเวลา 300 มิลลิวินาที กันสุ่มเบิ้ล
            std::this_thread::sleep_for(std::chrono::milliseconds(300));
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }

    return 0;
}