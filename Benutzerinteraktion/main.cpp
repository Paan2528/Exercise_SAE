#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <fstream> // ใช้สำหรับอ่านสถานะพินในระบบลินุกซ์
#include "LCD1602.h"

// ฟังก์ชันสำหรับอ่านค่าจากพินปุ่มกด (GPIO 17)
int getButtonValue()
{
    std::ifstream infile("/sys/class/gpio/gpio17/value");
    int val = 1; // ค่าเริ่มต้นเป็น 1 (ปล่อยปุ่ม)
    if (infile >> val)
    {
        infile.close();
    }
    return val;
}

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
        // เรียกฟังก์ชันอ่านค่า (ถ้ากดปุ่ม ค่ากระแสไฟจะถูกดึงลงกราวด์กลายเป็น 0)
        if (getButtonValue() == 0)
        {
            int index = rand() % 4;

            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print(text[index]);

            lcd.setCursor(0, 1);
            lcd.print("Random!");

            // หน่วงเวลา 300 มิลลิวินาที กันปุ่มเบิ้ล
            std::this_thread::sleep_for(std::chrono::milliseconds(300));
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }

    return 0;
}