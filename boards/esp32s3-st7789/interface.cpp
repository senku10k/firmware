#include "core/powerSave.h"
#include "core/utils.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include <interface.h>

#define JOY_X_PIN 1
#define JOY_Y_PIN 2
#define JOY_BTN_PIN 4

void _setup_gpio() {
    bruceConfigPins.rotation = 1;
    bruceConfigPins.irTx = 40;
    bruceConfigPins.i2c_bus = {(gpio_num_t)8, (gpio_num_t)9};
    bruceConfigPins.rfTx = 8;
    bruceConfigPins.rfRx = 9;
    bruceConfigPins.uart_bus = {(gpio_num_t)44, (gpio_num_t)43};
    bruceConfigPins.gps_bus = {(gpio_num_t)44, (gpio_num_t)43};
    bruceConfigPins.badusb_bus = {(gpio_num_t)9, (gpio_num_t)8};
    bruceConfigPins.outer_bus = {(gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)10};
    bruceConfigPins.PN532_bus = {(gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)10};
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)10, (gpio_num_t)9
    };
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)14, (gpio_num_t)16
    };
    bruceConfigPins.SDCARD_bus = {(gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)4};

    pinMode(JOY_BTN_PIN, INPUT_PULLUP);
    bruceConfig.colorInverted = 0;
}

void _post_setup_gpio() {
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
}

void _setBrightness(uint8_t brightval) { hal_bright_set(TFT_BL, brightval); }

void InputHandler(void) {
    static unsigned long lastMove = 0;
    checkPowerSaveTime();

    // Нажатие на джойстик (OK / Выбор)
    if (digitalRead(JOY_BTN_PIN) == LOW) {
        if (!wakeUpScreen()) AnyKeyPress = true;
        SelPress = true;
        unsigned long tmp = millis();
        while ((millis() - tmp) < 250 && digitalRead(JOY_BTN_PIN) == LOW);
        return;
    }

    // Движения стика (с задержкой 180 мс против ложных срабатываний)
    if (millis() - lastMove > 180) {
        int xVal = analogRead(JOY_X_PIN);
        int yVal = analogRead(JOY_Y_PIN);

        if (yVal < 1000) { // Вверх / Назад по списку
            if (!wakeUpScreen()) AnyKeyPress = true;
            PrevPress = true;
            lastMove = millis();
        } else if (yVal > 3000) { // Вниз / Вперед по списку
            if (!wakeUpScreen()) AnyKeyPress = true;
            NextPress = true;
            lastMove = millis();
        } else if (xVal < 1000) { // Влево (Выход / Назад)
            if (!wakeUpScreen()) AnyKeyPress = true;
            EscPress = true;
            lastMove = millis();
        } else if (xVal > 3000) { // Вправо (Выбор / Вперед)
            if (!wakeUpScreen()) AnyKeyPress = true;
            SelPress = true;
            lastMove = millis();
        }
    }
}

void powerOff() { esp_deep_sleep_start(); }

void goToDeepSleep() { esp_deep_sleep_start(); }

void checkReboot() {}
