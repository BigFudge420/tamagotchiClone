#include "./oledScreen.h"
#include "../game/config.h"
#include "../sprites/flowerSprite.h"
#include "./rtcModule.h"
#include <U8g2lib.h>
#include <Wire.h>

U8G2_SSD1306_128X64_NONAME_1_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);

void i2cBusRecovery() {
    pinMode(A4, INPUT_PULLUP);
    pinMode(A5, INPUT_PULLUP);
    delayMicroseconds(10);

    // Send 9 clock pulses on SCL to let any hung slave finish its byte and
    // release SDA
    pinMode(A5, OUTPUT);
    for (uint8_t i = 0; i < 16; i++) {
        digitalWrite(A5, LOW);
        delayMicroseconds(10);
        digitalWrite(A5, INPUT_PULLUP);
        delayMicroseconds(10);

        if (digitalRead(A4) == HIGH && digitalRead(A5) == HIGH) {
            break;
        }
    }

    // 3. Generate a standard open-drain STOP condition
    pinMode(A4, OUTPUT);
    digitalWrite(A4, LOW);
    delayMicroseconds(10);

    pinMode(A5, OUTPUT);
    digitalWrite(A5, LOW);
    delayMicroseconds(10);

    pinMode(A5, INPUT_PULLUP); // SCL goes HIGH
    delayMicroseconds(10);

    pinMode(A4, INPUT_PULLUP); // SDA goes HIGH while SCL is HIGH = STOP
    delayMicroseconds(50);
}

void oledInit() {
    Serial.println(F("[OLED] Starting init..."));
    Serial.print(F("[OLED] Free RAM before init: "));
    Serial.print(freeRAM());
    Serial.println(F(" bytes"));

    // Check and recover I2C bus if SDA or SCL is stuck LOW
    pinMode(A4, INPUT_PULLUP);
    pinMode(A5, INPUT_PULLUP);
    delayMicroseconds(20);
    if (digitalRead(A4) == LOW || digitalRead(A5) == LOW) {
        Serial.println(F("[OLED] Stuck bus detected, running recovery..."));
        i2cBusRecovery();
        Serial.println(F("[OLED] Recovery complete."));
    }

    // Always initialize Wire at safe 100kHz standard speed
    Wire.begin();
    Wire.setClock(
        100000); // 100kHz standard speed for stable SSD1306 communication
    Wire.setWireTimeout(25000, false);

    // Auto-detect I2C address (0x3C or 0x3D)
    uint8_t detectedAddress = 0;
    Wire.beginTransmission(OLED_ADDRESS);
    if (Wire.endTransmission() == 0) {
        detectedAddress = OLED_ADDRESS;
        Serial.println(F("[OLED] Found OLED at 0x3C"));
    } else {
        Serial.println(F("[OLED] 0x3C not responding, probing 0x3D..."));
        Wire.beginTransmission(0x3D);
        if (Wire.endTransmission() == 0) {
            detectedAddress = 0x3D;
            Serial.println(F("[OLED] Found OLED at 0x3D"));
        }
    }

    if (detectedAddress == 0) {
        Serial.println(
            F("[OLED] ERROR: No OLED ACK detected on 0x3C or 0x3D!"));
        return;
    }

    // Initialize SSD1306 with the detected address
    display.setI2CAddress(detectedAddress * 2);
    if (!display.begin()) {
        Serial.println(
            F("[OLED] ERROR: SSD1306 allocation or communication failed!"));
        return;
    }

    display.setDrawColor(1);

    Serial.print(F("[OLED] Initialized. Free RAM: "));
    Serial.print(freeRAM());
    Serial.println(F(" bytes"));

    Serial.println(F("[OLED] Rendering start screen..."));
    startScreen();
    Serial.println(F("[OLED] Start screen rendered successfully"));
}

void startScreen() {
    display.setFont(u8g2_font_helvB14_tr);
    uint16_t w_title = display.getStrWidth("GREMLINS");

    display.setFont(u8g2_font_helvB08_tr);
    uint16_t w_start = display.getStrWidth("Press To Start");
    uint16_t h_start = display.getAscent();

    display.setFontPosTop();
    display.firstPage();
    do {
        display.setDrawColor(1);
        display.setFont(u8g2_font_helvB14_tr);
        display.drawStr((SCREEN_WIDTH - w_title) / 2, 0, "GREMLINS");

        display.setFont(u8g2_font_helvB08_tr);
        display.drawStr((SCREEN_WIDTH - w_start) / 2,
                        (SCREEN_HEIGHT - h_start) / 2, "Press To Start");
    } while (display.nextPage());
}

void mainMenu() {
    static const char str0[] PROGMEM = "New Game";
    static const char str1[] PROGMEM = "Load Game";
    static const char str2[] PROGMEM = "Back";
    static const char *const labels[] PROGMEM = {str0, str1, str2};

    const uint8_t boxX = 64, boxY = 15;
    char text_buffer[3][12];
    uint8_t w_array[3];

    display.setFont(u8g2_font_helvB08_tr);
    display.setFontPosTop();
    uint8_t text_h = display.getAscent();

    for (uint8_t i = 0; i < 3; i++) {
        char *label_ptr = (char *)pgm_read_ptr(&labels[i]);
        strcpy_P(text_buffer[i], label_ptr);
        w_array[i] = display.getStrWidth(text_buffer[i]);
    }

    display.firstPage();
    do {
        for (uint8_t i = 0; i < static_cast<uint8_t>(MainMenuOption::COUNT); i++) {
            uint8_t y = 5 + i * 20;

            if (static_cast<uint8_t>(getMenuOption()) == i) {
                display.setDrawColor(1);
                display.drawRBox(32, y, boxX, boxY, 5);
                display.setDrawColor(0);
            } else {
                display.setDrawColor(1);
                display.drawRFrame(32, y, boxX, boxY, 5);
            }

            display.drawStr(32 + (boxX - w_array[i]) / 2,
                            y + (boxY - text_h) / 2, text_buffer[i]);
        }
    } while (display.nextPage());

    display.setDrawColor(1); // Restore draw color to default
}

void oledUpdate(const char *text, int x, int y, uint8_t size) {
    switch (size) {
    case 1:
        display.setFont(u8g2_font_profont11_tr);
        break;
    case 2:
        display.setFont(u8g2_font_helvB14_tr);
        break;
    default:
        display.setFont(u8g2_font_profont11_tr);
        break;
    }

    display.setFontPosTop();
    display.firstPage();
    do {
        display.setDrawColor(1);
        display.drawStr(x, y, text);
    } while (display.nextPage());
}

void drawSprite(const unsigned char *bitmap, uint8_t x, uint8_t y, uint8_t w,
                uint8_t h) {
    display.firstPage();
    do {
        display.setDrawColor(1);
        display.drawXBMP(x, y, w, h, bitmap);
    } while (display.nextPage());
}

void drawFlowerScreen(const unsigned char *bitmap) {
    char buffer[30];
    snprintf(buffer, sizeof(buffer), "Flower Health: %d", flowerHealth);

    display.firstPage();
    do {
        display.setDrawColor(1);
        display.drawXBMP(FLOWER_X, FLOWER_Y, FLOWER_WIDTH, FLOWER_HEIGHT,
                         bitmap);
        display.drawStr(0, 0, buffer);
    } while (display.nextPage());
}

void clockScreen() {
    const RtcDateTime now = getDateTime();

    static const char day0[] PROGMEM = "Sunday";
    static const char day1[] PROGMEM = "Monday";
    static const char day2[] PROGMEM = "Tuesday";
    static const char day3[] PROGMEM = "Wednesday";
    static const char day4[] PROGMEM = "Thursday";
    static const char day5[] PROGMEM = "Friday";
    static const char day6[] PROGMEM = "Saturday";

    static const char *const daysOfWeek[] PROGMEM = {day0, day1, day2, day3,
                                                     day4, day5, day6};

    char text[3][20];
    uint8_t w_array[3];
    uint8_t y_pos[3];

    snprintf(text[0], sizeof(text[0]), "%02d/%02d/%02d", now.Day(), now.Month(),
             now.Year() % 100);
    snprintf(text[1], sizeof(text[1]), "%02d:%02d:%02d", now.Hour(),
             now.Minute(), now.Second());

    uint8_t day = now.DayOfWeek();
    if (day > 6) {
        day = 0;
    }
    strcpy_P(text[2], (PGM_P)pgm_read_ptr(&daysOfWeek[day]));

    display.setFont(u8g2_font_profont11_tr);
    w_array[0] = display.getStrWidth(text[0]);
    w_array[2] = display.getStrWidth(text[2]);
    uint8_t h_small = display.getAscent();

    display.setFont(u8g2_font_helvB14_tr);
    w_array[1] = display.getStrWidth(text[1]);
    uint8_t h_large = display.getAscent();

    y_pos[0] = ((SCREEN_HEIGHT - h_small) / 2) - 20;
    y_pos[1] = (SCREEN_HEIGHT - h_large) / 2;
    y_pos[2] = ((SCREEN_HEIGHT - h_small) / 2) + 20;

    display.setFontPosTop();
    display.firstPage();
    do {
        display.setDrawColor(1);

        display.setFont(u8g2_font_profont11_tr);
        display.drawStr((SCREEN_WIDTH - w_array[0]) / 2, y_pos[0], text[0]);
        display.drawStr((SCREEN_WIDTH - w_array[2]) / 2, y_pos[2], text[2]);

        display.setFont(u8g2_font_helvB14_tr);
        display.drawStr((SCREEN_WIDTH - w_array[1]) / 2, y_pos[1], text[1]);
    } while (display.nextPage());
}
