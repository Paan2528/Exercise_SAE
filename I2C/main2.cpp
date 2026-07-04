#include <gpiod.h>
#include <iostream>
#include <unistd.h>
#include <string>

// GPIO (BCM) อ้างอิงตามแผนผังใน image_6.png
const int RS = 26;
const int EN = 19;
const int D4 = 13;
const int D5 = 6;
const int D6 = 5;
const int D7 = 11;

struct gpiod_line_request *line_request = nullptr;

// ลำดับดัชนีอ้างอิงขาภายในกลุ่ม
enum
{
    INDEX_RS,
    INDEX_EN,
    INDEX_D4,
    INDEX_D5,
    INDEX_D6,
    INDEX_D7,
    NUM_LINES
};

void gpioWrite(int line_index, int value)
{
    if (line_request)
    {
        gpiod_line_request_set_value(line_request, line_index,
                                     value ? GPIOD_LINE_VALUE_ACTIVE : GPIOD_LINE_VALUE_INACTIVE);
    }
}

// ปรับ Timing ให้ช้าลงเพื่อให้เข้ากับความเร็วของ Raspberry Pi 5
void pulseEnable()
{
    gpioWrite(INDEX_EN, 0);
    usleep(20); // หน่วงเวลาเพิ่มขึ้น
    gpioWrite(INDEX_EN, 1);
    usleep(20);
    gpioWrite(INDEX_EN, 0);
    usleep(500); // รอให้หน้าจอดึงข้อมูลเสร็จ
}

void write4Bits(int value)
{
    gpioWrite(INDEX_D4, (value >> 0) & 1);
    gpioWrite(INDEX_D5, (value >> 1) & 1);
    gpioWrite(INDEX_D6, (value >> 2) & 1);
    gpioWrite(INDEX_D7, (value >> 3) & 1);
    pulseEnable();
}

void sendByte(int value, bool mode)
{
    gpioWrite(INDEX_RS, mode ? 1 : 0);
    write4Bits(value >> 4);
    write4Bits(value & 0x0F);
}

void command(int value)
{
    sendByte(value, false);
    usleep(2000); // เผื่อเวลาให้หน้าจอทำตามคำสั่ง (เช่น ล้างจอ)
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
    // ลำดับขั้นตอนการสั่งรันหน้าจอโหมด 4-Bit แบบมาตรฐาน
    usleep(50000);
    write4Bits(0x03);
    usleep(5000);
    write4Bits(0x03);
    usleep(5000);
    write4Bits(0x03);
    usleep(5000);
    write4Bits(0x02);
    usleep(2000);

    command(0x28); // 4-bit mode, 2 lines, 5x8 dots
    command(0x0C); // Display ON, Cursor OFF
    command(0x06); // Entry mode: Move cursor right
    command(0x01); // Clear Display
    usleep(5000);
}

int main()
{
    // บังคับเปิดใช้ gpiochip4 ซึ่งเป็นชิปควบคุม I/O หลักบน Raspberry Pi 5 เท่านั้น
    struct gpiod_chip *chip = gpiod_chip_open("/dev/gpiochip4");
    if (!chip)
    {
        std::cout << "Error: Cannot open /dev/gpiochip4 (Pi 5 GPIO Chip)\n";
        return 1;
    }

    // เตรียมค่าตั้งค่าให้ทุกขาเป็น OUTPUT
    struct gpiod_line_settings *settings = gpiod_line_settings_new();
    gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_OUTPUT);

    struct gpiod_line_config *line_cfg = gpiod_line_config_new();
    unsigned int offsets[NUM_LINES] = {
        (unsigned int)RS, (unsigned int)EN,
        (unsigned int)D4, (unsigned int)D5, (unsigned int)D6, (unsigned int)D7};

    gpiod_line_config_add_line_settings(line_cfg, offsets, NUM_LINES, settings);

    struct gpiod_request_config *req_cfg = gpiod_request_config_new();
    gpiod_request_config_set_consumer(req_cfg, "lcd_pi5");

    // ร้องขอใช้งานกลุ่มขาขาพร้อมกัน
    line_request = gpiod_chip_request_lines(chip, req_cfg, line_cfg);

    // ล้างตัวแปรตั้งค่าออกจากแรม
    gpiod_line_settings_free(settings);
    gpiod_line_config_free(line_cfg);
    gpiod_request_config_free(req_cfg);

    if (!line_request)
    {
        std::cout << "Error: Failed to request GPIO lines. Pin might be busy.\n";
        gpiod_chip_close(chip);
        return 1;
    }

    // เริ่มสั่งเปิดหน้าจอ
    lcdInit();

    // แสดงข้อความ
    setCursor(0, 0);
    print("Hello SAE!");

    setCursor(0, 1);
    print("Raspberry Pi 5");

    // หน่วงเวลาให้ข้อความค้างไว้บนจอ 10 วินาที ก่อนจบโปรแกรม
    sleep(10);

    // คืนสิทธิ์การควบคุมขาให้ระบบ
    gpiod_line_request_release(line_request);
    gpiod_chip_close(chip);

    return 0;
}