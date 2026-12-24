#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "pico/stdlib.h"

#if __has_include("bsp/board_api.h")
#include "bsp/board_api.h"
#else
#include "bsp/board.h"
#endif

#include "tusb.h"
#include "usb_descriptors.h"

#define LED_PIN 25
#define START_DELAY_MS 5000
#define KEY_HOLD_MS 20
#define KEY_GAP_MS 40

static void service_delay(uint32_t duration_ms)
{
    for (uint32_t elapsed = 0; elapsed < duration_ms; elapsed++)
    {
        tud_task();
        sleep_ms(1);
    }
}

static void send_report(uint8_t modifier, const uint8_t keys[6])
{
    while (!tud_hid_ready() ||
           !tud_hid_keyboard_report(REPORT_ID_KEYBOARD, modifier, keys))
    {
        tud_task();
        sleep_ms(1);
    }
}

static bool type_character(char character)
{
    uint8_t key;
    uint8_t modifier = 0;

    if (character >= 'a' && character <= 'z')
    {
        key = HID_KEY_A + (uint8_t)(character - 'a');
    }
    else if (character >= 'A' && character <= 'Z')
    {
        key = HID_KEY_A + (uint8_t)(character - 'A');
        modifier = KEYBOARD_MODIFIER_LEFTSHIFT;
    }
    else if (character == ' ')
    {
        key = HID_KEY_SPACE;
    }
    else
    {
        return false;
    }

    const uint8_t keys[6] = {key, 0, 0, 0, 0, 0};
    const uint8_t no_keys[6] = {0};

    send_report(modifier, keys);
    service_delay(KEY_HOLD_MS);
    send_report(0, no_keys);
    service_delay(KEY_GAP_MS);

    return true;
}

static void blink_forever(void)
{
    while (true)
    {
        gpio_put(LED_PIN, 1);
        service_delay(100);
        gpio_put(LED_PIN, 0);
        service_delay(900);
    }
}

int main(void)
{
    board_init();
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, 1);

    tusb_init();
    while (!tud_mounted())
    {
        tud_task();
        sleep_ms(10);
    }

    service_delay(START_DELAY_MS);

    static const char message[] = "Pico USB HID demo";
    for (size_t i = 0; i < sizeof(message) - 1; i++)
    {
        if (!type_character(message[i]))
        {
            blink_forever();
        }
    }

    blink_forever();
}
