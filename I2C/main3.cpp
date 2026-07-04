#include <gpiod.h>
#include <iostream>
#include <unistd.h>
#include <string>

// GPIO (BCM) อ้างอิงตามผังใน image_6.png
const int RS = 26;
const int EN = 19;
const int D4 = 13;
const int D5 = 6;
const int D6 = 5;
const int D7 = 11;

// แยกตัวแปรจองขาออกจากกันเป็นอิสระ เพื่อป้องกันปัญหา Index สลับกัน
struct gpiod_line_request *req_RS = nullptr;
struct gpiod_line_request *req_EN = nullptr;
struct gpiod_line_request *req_D4 = nullptr;
struct gpiod_line_request *req_D5 = nullptr;
struct gpiod_line_request *req_D6 = nullptr;
struct gpiod_line_request *req_D7 = nullptr;

void gpioWrite(struct gpiod_line_request *req, int value)
{
    if (req)
    {
        gpiod_line_request_set_value(req, 0, value ? GPIOD_LINE_VALUE_ACTIVE : GPIOD_LINE_VALUE_INACTIVE);
    }
}

// ขยายการหน่วงเวลา (Timing) เพิ่มขึ้นอีก เพื่อให้จอ LCD ตอบสนองทันกระแสไฟของ Pi 5
void pulseEnable()
{
    gpioWrite(req_EN, 0);
    usleep(50);
    gpioWrite(req_EN, 1);
    usleep(50); // เปิดค้างไว้นานขึ้นให้ชิปจอรับรู้
    gpioWrite(req_EN, 0);
    usleep(1000); // รอให้สัญญาณนิ่ง
}

void write4Bits(int value)
{
    gpioWrite(req_D4, (value >> 0) & 1);
    gpioWrite(req_D5, (value >> 1) & 1);
    gpioWrite(req_D6, (value >> 2) & 1);
    gpioWrite(req_D7, (value >> 3) & 1);
    pulseEnable();
}

void sendByte(int value, bool mode)
{
    gpioWrite(req_RS, mode ? 1 : 0);
    write4Bits(value >> 4);
    write4Bits(value & 0x0F);
}

void command(int value)
{
    sendByte(value, false);
    usleep(3000);
}

void writeChar(char c)
{
    sendByte(c, true);
    usleep(100);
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
    // ลำดับเคลียร์ชิปหน้าจอเข้าโหมด 4-บิต (เพิ่มเวลาหน่วงช่วงเปิดตัว)
    usleep(100000);
    write4Bits(0x03);
    usleep(10000);
    write4Bits(0x03);
    usleep(5000);
    write4Bits(0x03);
    usleep(5000);
    write4Bits(0x02);
    usleep(5000);

    command(0x28); // 4-bit mode, 2 lines, 5x8 dots
    command(0x0C); // Display ON, Cursor OFF
    command(0x06); // Entry mode: Move right
    command(0x01); // Clear Display
    usleep(10000);
}

// ฟังก์ชันช่วยย่นระยะเวลาการขอสิทธิ์ขา
struct gpiod_line_request *requestSingleOutput(struct gpiod_chip *chip, unsigned int offset, const char *name)
{
    struct gpiod_line_settings *settings = gpiod_line_settings_new();
    gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_OUTPUT);

    struct gpiod_line_config *line_cfg = gpiod_line_config_new();
    gpiod_line_config_add_line_settings(line_cfg, &offset, 1, settings);

    struct gpiod_request_config *req_cfg = gpiod_request_config_new();
    gpiod_request_config_set_consumer(req_cfg, name);

    struct gpiod_line_request *req = gpiod_chip_request_lines(chip, req_cfg, line_cfg);

    gpiod_line_settings_free(settings);
    gpiod_line_config_free(line_cfg);
    gpiod_request_config_free(req_cfg);
    return req;
}

int main()
{
    // เปิดการเชื่อมต่อชิป I/O ของ Raspberry Pi 5
    struct gpiod_chip *chip = gpiod_chip_open("/dev/gpiochip4");
    if (!chip)
    {
        std::cout << "Error: Cannot open /dev/gpiochip4\n";
        return 1;
    }

    // ทำการแยกจองทีละขาแบบอิสระ ไม่แชร์อาเรย์ร่วมกัน
    req_RS = requestSingleOutput(chip, RS, "lcd_rs");
    req_EN = requestSingleOutput(chip, EN, "lcd_en");
    req_D4 = requestSingleOutput(chip, D4, "lcd_d4");
    req_D5 = requestSingleOutput(chip, D5, "lcd_d5");
    req_D6 = requestSingleOutput(chip, D6, "lcd_d6");
    req_D7 = requestSingleOutput(chip, D7, "lcd_d7");

    if (!req_RS || !req_EN || !req_D4 || !req_D5 || !req_D6 || !req_D7)
    {
        std::cout << "Error: One or more GPIO lines are busy or failed to request!\n";
        if (req_RS)
            gpiod_line_request_release(req_RS);
        if (req_EN)
            gpiod_line_request_release(req_EN);
        if (req_D4)
            gpiod_line_request_release(req_D4);
        if (req_D5)
            gpiod_line_request_release(req_D5);
        if (req_D6)
            gpiod_line_request_release(req_D6);
        if (req_D7)
            gpiod_line_request_release(req_D7);
        gpiod_chip_close(chip);
        return 1;
    }

    // เริ่มการทำงานจอ
    lcdInit();

    // พิมพ์ข้อความ
    setCursor(0, 0);
    print("Hello SAE!");

    setCursor(0, 1);
    print("Raspberry Pi 5");

    // ให้ข้อความแช่ค้างไว้ 15 วินาที
    sleep(15);

    // ปล่อยคืนสถานะขาให้กับระบบ OS
    gpiod_line_request_release(req_RS);
    gpiod_line_request_release(req_EN);
    gpiod_line_request_release(req_D4);
    gpiod_line_request_release(req_D5);
    gpiod_line_request_release(req_D6);
    gpiod_line_request_release(req_D7);
    gpiod_chip_close(chip);

    return 0;
}