#include "pico/stdlib.h"
#include "unity.h"
#include <stdio.h>
#include <stdlib.h>

#include "hardware/i2c.h"
#include "sensor/ltr390.h"

#define I2C_BUS i2c0
#define I2C_SDA 16
#define I2C_SCL 17
#define I2C_ADDRESS LTR390_DEFAULT_ADDR
#define I2C_BAUDRATE 100000

ltr390_t ltr390;

void setUp(void) {
    TEST_ASSERT_TRUE(ltr390_init_struct(&ltr390, I2C_BUS, I2C_ADDRESS, I2C_BAUDRATE, NULL, false));
    TEST_ASSERT_TRUE(ltr390_soft_reset(&ltr390));
}

void tearDown(void) {
}

void test_soft_reset(void) {
    ltr390_Mode_t modeRead;
    ltr390_Resolution_t resRead;
    ltr390_MeasRate_t measRateRead;
    ltr390_Gain_t gainRead;
    bool enabled;

    TEST_ASSERT_FALSE(ltr390_soft_reset(NULL));
    TEST_ASSERT_TRUE(ltr390_soft_reset(&ltr390));

    TEST_ASSERT_EQUAL_INT(LTR390_DEFAULT_MODE, ltr390.config.mode);
    TEST_ASSERT_EQUAL_INT(LTR390_DEFAULT_RESOLUTION, ltr390.config.res);
    TEST_ASSERT_EQUAL_INT(LTR390_DEFAULT_MEAS_RATE, ltr390.config.measRate);
    TEST_ASSERT_EQUAL_INT(LTR390_DEFAULT_GAIN, ltr390.config.gain);
    TEST_ASSERT_FALSE(ltr390.config.enabled);

    TEST_ASSERT_TRUE(ltr390_read_mode(&ltr390, &modeRead));
    TEST_ASSERT_TRUE(ltr390_read_resolution(&ltr390, &resRead));
    TEST_ASSERT_TRUE(ltr390_read_meas_rate(&ltr390, &measRateRead));
    TEST_ASSERT_TRUE(ltr390_read_gain(&ltr390, &gainRead));
    TEST_ASSERT_TRUE(ltr390_is_enabled(&ltr390, &enabled));

    TEST_ASSERT_EQUAL_INT(LTR390_DEFAULT_MODE, modeRead);
    TEST_ASSERT_EQUAL_INT(LTR390_DEFAULT_RESOLUTION, resRead);
    TEST_ASSERT_EQUAL_INT(LTR390_DEFAULT_MEAS_RATE, measRateRead);
    TEST_ASSERT_EQUAL_INT(LTR390_DEFAULT_GAIN, gainRead);
    TEST_ASSERT_FALSE(enabled);
}

void test_mode(void) {
    ltr390_Mode_t modeRead;

    TEST_ASSERT_FALSE(ltr390_set_mode(NULL, LTR390_UVS_MODE));
    TEST_ASSERT_FALSE(ltr390_read_mode(NULL, NULL));
    TEST_ASSERT_FALSE(ltr390_read_mode(&ltr390, NULL));
    TEST_ASSERT_FALSE(ltr390_read_mode(NULL, &modeRead));

    TEST_ASSERT_TRUE(ltr390_set_mode(&ltr390, LTR390_UVS_MODE));
    TEST_ASSERT_TRUE(ltr390_read_mode(&ltr390, &modeRead));
    TEST_ASSERT_EQUAL_INT(LTR390_UVS_MODE, modeRead);

    TEST_ASSERT_TRUE(ltr390_set_mode(&ltr390, LTR390_ALS_MODE));
    TEST_ASSERT_TRUE(ltr390_read_mode(&ltr390, &modeRead));
    TEST_ASSERT_EQUAL_INT(LTR390_ALS_MODE, modeRead);
}

void test_enable(void) {
    bool enabledRead;

    TEST_ASSERT_FALSE(ltr390_enable(NULL, true));
    TEST_ASSERT_FALSE(ltr390_is_enabled(NULL, &enabledRead));
    TEST_ASSERT_FALSE(ltr390_is_enabled(&ltr390, NULL));

    TEST_ASSERT_TRUE(ltr390_enable(&ltr390, true));
    TEST_ASSERT_TRUE(ltr390_is_enabled(&ltr390, &enabledRead));
    TEST_ASSERT_TRUE(enabledRead);

    TEST_ASSERT_TRUE(ltr390_enable(&ltr390, false));
    TEST_ASSERT_TRUE(ltr390_is_enabled(&ltr390, &enabledRead));
    TEST_ASSERT_FALSE(enabledRead);

    TEST_ASSERT_EQUAL_INT(ltr390.config.enabled, enabledRead);
}

void test_resolutions(void) {
    ltr390_Resolution_t resRead;

    TEST_ASSERT_FALSE(ltr390_set_resolution(NULL, LTR390_RES_20BIT));
    TEST_ASSERT_FALSE(ltr390_read_resolution(NULL, NULL));
    TEST_ASSERT_FALSE(ltr390_read_resolution(&ltr390, NULL));
    TEST_ASSERT_FALSE(ltr390_read_resolution(NULL, &resRead));

    ltr390_Resolution_t resolutions[] = {
        LTR390_RES_20BIT,
        LTR390_RES_19BIT,
        LTR390_RES_18BIT,
        LTR390_RES_17BIT,
        LTR390_RES_16BIT,
        LTR390_RES_13BIT
    };

    for (size_t i = 0; i < sizeof(resolutions)/sizeof(resolutions[0]); i++) {
        TEST_ASSERT_TRUE(ltr390_set_resolution(&ltr390, resolutions[i]));
        TEST_ASSERT_TRUE(ltr390_read_resolution(&ltr390, &resRead));
        TEST_ASSERT_EQUAL_INT(resolutions[i], resRead);
        TEST_ASSERT_EQUAL_INT(ltr390.config.res, resolutions[i]);
    }
}

void test_meas_rate(void) {
    ltr390_MeasRate_t rateRead;

    TEST_ASSERT_FALSE(ltr390_set_meas_rate(NULL, LTR390_MEAS_RATE_25MS));
    TEST_ASSERT_FALSE(ltr390_read_meas_rate(NULL, NULL));
    TEST_ASSERT_FALSE(ltr390_read_meas_rate(&ltr390, NULL));
    TEST_ASSERT_FALSE(ltr390_read_meas_rate(NULL, &rateRead));

    ltr390_MeasRate_t rates[] = {
        LTR390_MEAS_RATE_25MS,
        LTR390_MEAS_RATE_50MS,
        LTR390_MEAS_RATE_100MS,
        LTR390_MEAS_RATE_200MS,
        LTR390_MEAS_RATE_500MS,
        LTR390_MEAS_RATE_1000MS,
        LTR390_MEAS_RATE_2000MS,
        LTR390_MEAS_RATE_2000MS_ALT
    };

    for (size_t i = 0; i < sizeof(rates)/sizeof(rates[0]); i++) {
        TEST_ASSERT_TRUE(ltr390_set_meas_rate(&ltr390, rates[i]));
        sleep_ms(5);
        TEST_ASSERT_TRUE(ltr390_read_meas_rate(&ltr390, &rateRead));
        TEST_ASSERT_EQUAL_INT(rates[i], rateRead);
        TEST_ASSERT_EQUAL_INT(ltr390.config.measRate, rates[i]);
    }
}

void test_gain(void) {
    ltr390_Gain_t gainRead;

    TEST_ASSERT_FALSE(ltr390_set_gain(NULL, LTR390_GAIN_1));
    TEST_ASSERT_FALSE(ltr390_read_gain(NULL, NULL));
    TEST_ASSERT_FALSE(ltr390_read_gain(&ltr390, NULL));
    TEST_ASSERT_FALSE(ltr390_read_gain(NULL, &gainRead));

    ltr390_Gain_t gains[] = {
        LTR390_GAIN_1,
        LTR390_GAIN_3,
        LTR390_GAIN_6,
        LTR390_GAIN_9,
        LTR390_GAIN_18
    };

    for (size_t i = 0; i < sizeof(gains) / sizeof(gains[0]); i++) {
        TEST_ASSERT_TRUE(ltr390_set_gain(&ltr390, gains[i]));
        TEST_ASSERT_TRUE(ltr390_read_gain(&ltr390, &gainRead));
        TEST_ASSERT_EQUAL_INT(gains[i], gainRead);
        TEST_ASSERT_EQUAL_INT(ltr390.config.gain, gains[i]);
    }
}

void test_id(void) {
    uint8_t fullId;
    uint8_t partId;
    uint8_t revId;

    TEST_ASSERT_FALSE(ltr390_read_full_id(NULL, &fullId));
    TEST_ASSERT_FALSE(ltr390_read_full_id(&ltr390, NULL));
    TEST_ASSERT_FALSE(ltr390_read_id(NULL, &partId, &revId));

    TEST_ASSERT_TRUE(ltr390_read_full_id(&ltr390, &fullId));

    TEST_ASSERT_TRUE(ltr390_read_id(&ltr390, &partId, &revId));
    TEST_ASSERT_EQUAL_UINT8(0xB, partId);
    TEST_ASSERT_LESS_THAN_UINT8(0x10, revId);

    revId = 0xFF;
    TEST_ASSERT_TRUE(ltr390_read_id(&ltr390, &partId, NULL));
    TEST_ASSERT_EQUAL_UINT8(0xB, partId);
    TEST_ASSERT_EQUAL_UINT8(0xFF, revId);

    partId = 0xFF;
    TEST_ASSERT_TRUE(ltr390_read_id(&ltr390, NULL, &revId));
    TEST_ASSERT_LESS_THAN_UINT8(0x10, revId);
    TEST_ASSERT_EQUAL_UINT8(0xFF, partId);
}

void test_interrupt(void) {
    ltr390_IntSources_t sourceRead;
    bool enabledRead;

    TEST_ASSERT_FALSE(ltr390_set_interrupt(NULL, LTR390_INT_SOURCE_ALS, true));
    TEST_ASSERT_FALSE(ltr390_read_interrupt(NULL, &sourceRead, &enabledRead));

    TEST_ASSERT_TRUE(ltr390_set_interrupt(&ltr390, LTR390_INT_SOURCE_ALS, true));
    TEST_ASSERT_TRUE(ltr390_read_interrupt(&ltr390, &sourceRead, &enabledRead));
    TEST_ASSERT_EQUAL_INT(LTR390_INT_SOURCE_ALS, sourceRead);
    TEST_ASSERT_TRUE(enabledRead);

    TEST_ASSERT_TRUE(ltr390_set_interrupt(&ltr390, LTR390_INT_SOURCE_ALS, false));
    TEST_ASSERT_TRUE(ltr390_read_interrupt(&ltr390, &sourceRead, &enabledRead));
    TEST_ASSERT_EQUAL_INT(LTR390_INT_SOURCE_ALS, sourceRead);
    TEST_ASSERT_FALSE(enabledRead);

    TEST_ASSERT_TRUE(ltr390_set_interrupt(&ltr390, LTR390_INT_SOURCE_UVS, true));
    TEST_ASSERT_TRUE(ltr390_read_interrupt(&ltr390, &sourceRead, &enabledRead));
    TEST_ASSERT_EQUAL_INT(LTR390_INT_SOURCE_UVS, sourceRead);
    TEST_ASSERT_TRUE(enabledRead);

    TEST_ASSERT_TRUE(ltr390_set_interrupt(&ltr390, LTR390_INT_SOURCE_UVS, false));
    TEST_ASSERT_TRUE(ltr390_read_interrupt(&ltr390, &sourceRead, &enabledRead));
    TEST_ASSERT_EQUAL_INT(LTR390_INT_SOURCE_UVS, sourceRead);
    TEST_ASSERT_FALSE(enabledRead);

    enabledRead = true;
    TEST_ASSERT_TRUE(ltr390_read_interrupt(&ltr390, &sourceRead, NULL));
    TEST_ASSERT((sourceRead == LTR390_INT_SOURCE_ALS) || (sourceRead == LTR390_INT_SOURCE_UVS));
    TEST_ASSERT_EQUAL(true, enabledRead);

    sourceRead = true;
    TEST_ASSERT_TRUE(ltr390_read_interrupt(&ltr390, NULL, &enabledRead));
    TEST_ASSERT((enabledRead == true) || (enabledRead == false));
    TEST_ASSERT_EQUAL(true, sourceRead);
}

void test_int_persistence(void) {
    ltr390_IntPersist_t persistRead;

    TEST_ASSERT_FALSE(ltr390_set_int_persistence(NULL, LTR390_INT_1_CONSECUTIVE_OUT));
    TEST_ASSERT_FALSE(ltr390_read_int_presistence(NULL, NULL));
    TEST_ASSERT_FALSE(ltr390_read_int_presistence(&ltr390, NULL));
    TEST_ASSERT_FALSE(ltr390_read_int_presistence(NULL, &persistRead));

    ltr390_IntPersist_t persistValues[] = {
        LTR390_INT_1_CONSECUTIVE_OUT, LTR390_INT_2_CONSECUTIVE_OUT,
        LTR390_INT_3_CONSECUTIVE_OUT, LTR390_INT_4_CONSECUTIVE_OUT,
        LTR390_INT_5_CONSECUTIVE_OUT, LTR390_INT_6_CONSECUTIVE_OUT,
        LTR390_INT_7_CONSECUTIVE_OUT, LTR390_INT_8_CONSECUTIVE_OUT,
        LTR390_INT_9_CONSECUTIVE_OUT, LTR390_INT_10_CONSECUTIVE_OUT,
        LTR390_INT_11_CONSECUTIVE_OUT, LTR390_INT_12_CONSECUTIVE_OUT,
        LTR390_INT_13_CONSECUTIVE_OUT, LTR390_INT_14_CONSECUTIVE_OUT,
        LTR390_INT_15_CONSECUTIVE_OUT, LTR390_INT_16_CONSECUTIVE_OUT
    };

    for (size_t i = 0; i < sizeof(persistValues)/sizeof(persistValues[0]); i++) {
        TEST_ASSERT_TRUE(ltr390_set_int_persistence(&ltr390, persistValues[i]));
        TEST_ASSERT_TRUE(ltr390_read_int_presistence(&ltr390, &persistRead));
        TEST_ASSERT_EQUAL_INT(persistValues[i], persistRead);
    }
}

void test_int_lux_uvi(void) {
    float valueRead;
    ltr390_Threshold_t thresholds[] = {LTR390_THRES_LOW, LTR390_THRES_HIGH};
    float luxValues[] = {1.5f, 50.0f, 123.45f, 1000.0f};
    float uviValues[] = {1.5f, 2.5f, 7.89f, 11.0f};

    TEST_ASSERT_FALSE(ltr390_set_int_lux(NULL, LTR390_THRES_LOW, 100.0f));
    TEST_ASSERT_FALSE(ltr390_read_int_lux(NULL, LTR390_THRES_LOW, &valueRead));
    TEST_ASSERT_FALSE(ltr390_read_int_lux(&ltr390, LTR390_THRES_LOW, NULL));

    TEST_ASSERT_FALSE(ltr390_set_int_uvi(NULL, LTR390_THRES_LOW, 5.0f));
    TEST_ASSERT_FALSE(ltr390_read_int_uvi(NULL, LTR390_THRES_LOW, &valueRead));
    TEST_ASSERT_FALSE(ltr390_read_int_uvi(&ltr390, LTR390_THRES_LOW, NULL));

    for (size_t t = 0; t < sizeof(thresholds)/sizeof(thresholds[0]); t++) {
        for (size_t i = 0; i < sizeof(luxValues)/sizeof(luxValues[0]); i++) {
            float luxSet = luxValues[i];
            TEST_ASSERT_TRUE(ltr390_set_int_lux(&ltr390, thresholds[t], luxSet));
            TEST_ASSERT_TRUE(ltr390_read_int_lux(&ltr390, thresholds[t], &valueRead));
            TEST_ASSERT_FLOAT_WITHIN(0.1f, luxSet, valueRead);
        }
    }

    for (size_t t = 0; t < sizeof(thresholds)/sizeof(thresholds[0]); t++) {
        for (size_t i = 0; i < sizeof(uviValues)/sizeof(uviValues[0]); i++) {
            float uviSet = uviValues[i];
            TEST_ASSERT_TRUE(ltr390_set_int_uvi(&ltr390, thresholds[t], uviSet));
            TEST_ASSERT_TRUE(ltr390_read_int_uvi(&ltr390, thresholds[t], &valueRead));
            TEST_ASSERT_FLOAT_WITHIN(0.1f, uviSet, valueRead);
        }
    }
}

void test_read_als_lux_uv(void) {
    uint32_t alsValue;
    float luxValue;
    uint32_t uvsValue;
    float uviValue;

    // Lectura ALS
    TEST_ASSERT_TRUE(ltr390_set_mode(&ltr390, LTR390_ALS_MODE));
    TEST_ASSERT_TRUE(ltr390_enable(&ltr390, true));

    sleep_ms(1000);
    TEST_ASSERT_TRUE(ltr390_read_als(&ltr390, &alsValue));
    printf("ALS: %lu\n", alsValue);

    sleep_ms(500);
    TEST_ASSERT_TRUE(ltr390_read_lux(&ltr390, &luxValue));
    printf("Lux: %f\n", luxValue);

    // Lectura UVS
    TEST_ASSERT_TRUE(ltr390_set_mode(&ltr390, LTR390_UVS_MODE));
    TEST_ASSERT_TRUE(ltr390_enable(&ltr390, true));

    sleep_ms(1000);
    TEST_ASSERT_TRUE(ltr390_read_uvs(&ltr390, &uvsValue));
    printf("UVS: %lu\n", uvsValue);

    sleep_ms(500);
    TEST_ASSERT_TRUE(ltr390_read_uvi(&ltr390, &uviValue));
    printf("UVI: %f\n", uviValue);

    TEST_ASSERT(alsValue >= 0);
    TEST_ASSERT(uvsValue >= 0);
}


int main(void) {
    stdio_init_all();

    i2c_init(I2C_BUS, I2C_BAUDRATE);
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    UNITY_BEGIN();
    RUN_TEST(test_soft_reset);
    RUN_TEST(test_mode);
    RUN_TEST(test_enable);
    RUN_TEST(test_resolutions);
    RUN_TEST(test_meas_rate);
    RUN_TEST(test_gain);
    RUN_TEST(test_id);
    RUN_TEST(test_interrupt);
    RUN_TEST(test_int_persistence);
    RUN_TEST(test_int_lux_uvi);
    /* RUN_TEST(test_read_als_lux_uv); */
    return UNITY_END();
}
