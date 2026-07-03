
#include <gpiod.h>
#include <iostream>
#include <unistd.h>
#include <string>

// GPIO (BCM)
// หมายเหตุ: บน Pi 5 ให้ใช้เลข BCM เดิมได้เลย libgpiod จะจัดการให้เอง
const int RS = 26;
const int EN = 19;
const int D4 = 13;
const int D5 = 6;
const int D6 = 5;
const int D7 = 11;

// สร้างตัวแปร Global สำหรับเก็บโครงสร้าง GPIO Lines
struct gpiod_line *line_RS, *line_EN, *line_D4, *line_D5, *line_D6, *line_D7;

// ฟังก์ชันจำลอง gpioWrite เดิม
void gpioWrite(struct gpiod_line *line, int value)
{
    if (line)
    {
        gpiod_line_set_value(line, value);
    }
}

void pulseEnable()
{
    gpioWrite(line_EN, 0);
    usleep(1);
    gpioWrite(line_EN, 1);
    usleep(1);
    gpioWrite(line_EN, 0);
    usleep(100);
}

void write4Bits(int value)
{
    gpioWrite(line_D4, (value >> 0) & 1);
    gpioWrite(line_D5, (value >> 1) & 1);
    gpioWrite(line_D6, (value >> 2) & 1);
    gpioWrite(line_D7, (value >> 3) & 1);
    pulseEnable();
}

void sendByte(int value, bool mode)
{
    gpioWrite(line_RS, mode ? 1 : 0);

    write4Bits(value >> 4);
    write4Bits(value & 0x0F);
}

void command(int value)
{
    sendByte(value, false);
}

void writeChar(char c)
{
    sendByte(c, true);
}

void print(std::string text)
{
    for (char c : text)
        writeChar(c);
}

void setCursor(int col, int row)
{
    int rowOffset[] = {0x00, 0x40};
    command(0x80 | (col + rowOffset[row]));
}

void lcdInit()
{
    usleep(50000);

    write4Bits(0x03);
    usleep(5000);

    write4Bits(0x03);
    usleep(5000);

    write4Bits(0x03);
    usleep(5000);

    write4Bits(0x02);

    command(0x28); // 4-bit, 2 lines
    command(0x0C); // Display ON
    command(0x06); // Cursor move
    command(0x01); // Clear
    usleep(2000);
}

int main()
{
    // 1. เปิดใช้งาน GPIO Chip สำหรับ Raspberry Pi 5 (มักจะเป็น gpiochip4 สำหรับควบคุมขาภายนอก)
    struct gpiod_chip *chip = gpiod_chip_open_by_name("gpiochip4");
    if (!chip)
    {
        // หากเปิด gpiochip4 ไม่ได้ ให้ลองเปิด gpiochip0 (ขึ้นอยู่กับ OS เวอร์ชันนั้นๆ)
        chip = gpiod_chip_open_by_name("gpiochip0");
    }

    if (!chip)
    {
        std::cout << "Failed to open GPIO chip\n";
        return 1;
    }

    // 2. ขอสิทธิ์ควบคุมขา (Request Lines) และตั้งค่าเป็น OUTPUT
    line_RS = gpiod_chip_get_line(chip, RS);
    line_EN = gpiod_chip_get_line(chip, EN);
    line_D4 = gpiod_chip_get_line(chip, D4);
    line_D5 = gpiod_chip_get_line(chip, D5);
    line_D6 = gpiod_chip_get_line(chip, D6);
    line_D7 = gpiod_chip_get_line(chip, D7);

    if (gpiod_line_request_output(line_RS, "lcd", 0) < 0 ||
        gpiod_line_request_output(line_EN, "lcd", 0) < 0 ||
        gpiod_line_request_output(line_D4, "lcd", 0) < 0 ||
        gpiod_line_request_output(line_D5, "lcd", 0) < 0 ||
        gpiod_line_request_output(line_D6, "lcd", 0) < 0 ||
        gpiod_line_request_output(line_D7, "lcd", 0) < 0)
    {
        std::cout << "Failed to request GPIO lines as output\n";
        gpiod_chip_close(chip);
        return 1;
    }

    // 3. เริ่มต้นทำงาน LCD
    lcdInit();

    setCursor(0, 0);
    print("Hello SAE!");

    setCursor(0, 1);
    print("Raspberry Pi");

    // 4. คืนสิทธิ์การควบคุม (แทน gpioTerminate เดิม)
    gpiod_line_release(line_RS);
    gpiod_line_release(line_EN);
    gpiod_line_release(line_D4);
    gpiod_line_release(line_D5);
    gpiod_line_release(line_D6);
    gpiod_line_release(line_D7);
    gpiod_chip_close(chip);

    return 0;
}