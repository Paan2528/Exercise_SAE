#include <gpiod.h>
#include <iostream>
#include <unistd.h>
#include <string>

// GPIO (BCM)
const int RS = 26;
const int EN = 19;
const int D4 = 13;
const int D5 = 6;
const int D6 = 5;
const int D7 = 11;

// ขา GPIO สำหรับ v2 จะเก็บใน struct gpiod_line_request
struct gpiod_line_request *line_request = nullptr;

// แมปค่า Offset ของขาแต่ละชื่อ เพื่อใช้เรียกแยกรายขา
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
        gpiod_line_request_set_value(line_request, line_index, value ? GPIOD_LINE_VALUE_ACTIVE : GPIOD_LINE_VALUE_INACTIVE);
    }
}

void pulseEnable()
{
    gpioWrite(INDEX_EN, 0);
    usleep(1);
    gpioWrite(INDEX_EN, 1);
    usleep(1);
    gpioWrite(INDEX_EN, 0);
    usleep(100);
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
    // 1. เปิดใช้งาน GPIO Chip ใน v2 จะใช้ gpiod_chip_open
    struct gpiod_chip *chip = gpiod_chip_open("/dev/gpiochip4");
    if (!chip)
    {
        chip = gpiod_chip_open("/dev/gpiochip0");
    }

    if (!chip)
    {
        std::cout << "Failed to open GPIO chip\n";
        return 1;
    }

    // 2. ตั้งค่าการ Request ขาพร้อมกันเป็นกลุ่มแบบ v2 API
    struct gpiod_line_settings *settings = gpiod_line_settings_new();
    gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_OUTPUT);

    struct gpiod_line_config *line_cfg = gpiod_line_config_new();
    unsigned int offsets[NUM_LINES] = {(unsigned int)RS, (unsigned int)EN, (unsigned int)D4, (unsigned int)D5, (unsigned int)D6, (unsigned int)D7};

    gpiod_line_config_add_line_settings(line_cfg, offsets, NUM_LINES, settings);

    struct gpiod_request_config *req_cfg = gpiod_request_config_new();
    gpiod_request_config_set_consumer(req_cfg, "lcdtest");

    // ทำการขอสิทธิ์คุมขาทั้งหมด
    line_request = gpiod_chip_request_lines(chip, req_cfg, line_cfg);

    // เคลียร์ memory ของการตั้งค่าที่ไม่ได้ใช้แล้ว
    gpiod_line_settings_free(settings);
    gpiod_line_config_free(line_cfg);
    gpiod_request_config_free(req_cfg);

    if (!line_request)
    {
        std::cout << "Failed to request GPIO lines\n";
        gpiod_chip_close(chip);
        return 1;
    }

    // 3. เริ่มต้นทำงาน LCD
    lcdInit();

    setCursor(0, 0);
    print("Hello SAE!");

    setCursor(0, 1);
    print("Raspberry Pi");

    // 4. ปิดและคืนสิทธิ์เมื่อจบโปรแกรม
    gpiod_line_request_release(line_request);
    gpiod_chip_close(chip);

    return 0;
}