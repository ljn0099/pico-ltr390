#include "pico/stdlib.h"
#include <stdio.h>
#include <stdlib.h>

#include "hardware/i2c.h"
#include "sensor/ltr390.h"

#define I2C_BUS i2c0
#define I2C_SDA 16
#define I2C_SCL 17
#define I2C_ADDRESS LTR390_DEFAULT_ADDR
#define I2C_BAUDRATE 100000

int main() {
    stdio_init_all();

    i2c_init(I2C_BUS, I2C_BAUDRATE);
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    ltr390_t ltr390;
    ltr390_init_struct(&ltr390, I2C_BUS, I2C_ADDRESS, I2C_BAUDRATE, NULL, false);
    if (!ltr390_soft_reset(&ltr390))
        return -1;

    float lux, uvi;
    if (!ltr390_set_mode(&ltr390, LTR390_ALS_MODE))
        return -1;
    if (!ltr390_enable(&ltr390, true))
        return -1;
    sleep_ms(1000);
    if (!ltr390_read_lux(&ltr390, &lux))
        return -1;
    printf("Lux: %f\n", lux);

    if (!ltr390_set_mode(&ltr390, LTR390_UVS_MODE))
        return -1;
    if (!ltr390_enable(&ltr390, true))
        return -1;
    sleep_ms(1000);
    if (!ltr390_read_uvi(&ltr390, &uvi))
        return -1;
    printf("UV Index: %f\n", uvi);
    return 0;
}
