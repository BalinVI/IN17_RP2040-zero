#include "IN17.h"
#include "hardware/i2c.h"
#include "pico/stdlib.h"

static uint8_t IN17_buffer[4] = {0b1111, 0b1111, 0b1111, 0b1111};
static uint16_t refresh_delay = 1;

static void send_to_pcf(uint8_t addr, uint8_t data) {
    i2c_write_blocking(i2c0, addr, &data, 1, false);
}

static void update_IN17(void) {

    uint8_t data1 = (IN17_buffer[1] << 4) | IN17_buffer[0];
    uint8_t data2 = (IN17_buffer[3] << 4) | IN17_buffer[2];

    send_to_pcf(DISPLAY_ADDR_1, data1);
    send_to_pcf(DISPLAY_ADDR_2, data2);

    if (refresh_delay > 0)
        sleep_ms(refresh_delay);
}

void IN17_init(void) {
    i2c_init(i2c0, 100000);
    gpio_set_function(0, GPIO_FUNC_I2C);
    gpio_set_function(1, GPIO_FUNC_I2C);
    gpio_pull_up(0);
    gpio_pull_up(1);

    IN17_clear();

    sleep_ms(100);
}

void IN17_set_brightness(uint16_t delay_ms) {
    if (delay_ms > 100) delay_ms = 100;
    refresh_delay = delay_ms;
}

void IN17_number(uint16_t number) {

    if (number > MAX_DISPLAY_NUMBER) number = MAX_DISPLAY_NUMBER;

    uint8_t digit_count = 0;
    uint16_t temp = number;

    if (temp == 0) {
        digit_count = 1;
    } else {
        while (temp > 0) {
            temp /= 10;
            digit_count++;
        }
    }

    for (int i = 0; i < 4; i++) {
        IN17_buffer[i] = 0b1111;
    }

    temp = number;

    char str[5];
    if (number == 0) {
        IN17_buffer[0] = 0;
        for (int i = 1; i < 4; i++) {
            IN17_buffer[i] = 0b1111;
        }
    }

    else {
        int pos = 0;
        temp = number;
        uint8_t digits[4];
        int id = 3;
        while (temp > 0) {
            digits[id] = temp % 10;
            temp /= 10;
            id--;
        }

        int start_pos = id + 1;

        for (int i = 0; i < 4; i++) {
            IN17_buffer[i] = 0b1111;
        }

        for (int i = start_pos; i < 4; i++) {
            int buf_pos = i - start_pos;
            if (buf_pos < 4) {
                IN17_buffer[buf_pos] = digits[i];
            }
        }
    }

    update_IN17();
}


void IN17_digit(uint8_t pos, uint8_t digit) {
    if (pos > 3) return;
    if (digit > 9) digit = 9;

    IN17_buffer[pos] = digit;
    update_IN17();
}

void IN17_digits(uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4) {
    if (d1 > 9) d1 = 9;
    if (d2 > 9) d2 = 9;
    if (d3 > 9) d3 = 9;
    if (d4 > 9) d4 = 9;

    IN17_buffer[0] = d1;
    IN17_buffer[1] = d2;
    IN17_buffer[2] = d3;
    IN17_buffer[3] = d4;

    update_IN17();
}

void IN17_clear(void) {

    for (int i = 0; i < 4; i++) {
        IN17_buffer[i] = 0b1111;
    }

    update_IN17();
}

void IN17_test(void) {

    for (uint16_t i = 0; i <= 9999; i += 1111) {
        IN17_number(i);
        sleep_ms(1000);

        if (i == 9999)
            break;

    }
}
