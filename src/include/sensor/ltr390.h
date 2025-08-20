/**
 * @file ltr390.h
 * @brief LTR390 I2C Library for the Raspberry Pi pico-sdk
 *
 * @author ljn0099
 *
 * @license MIT License
 * Copyright (c) 2025 ljn0099
 *
 * See LICENSE file for details.
 */
#ifndef LTR390_H
#define LTR390_H

#include "hardware/i2c.h"

#define LTR390_DEFAULT_ADDR 0x53

#define LTR390_UVI_SENSITIVITY 2300 // Sensitivity at 160 counts with gain 18 and 20BIT resolution

#define LTR390_CTRL_REG 0x00
#define LTR390_MEAS_CFG_REG 0x04
#define LTR390_GAIN_CFG_REG 0x05
#define LTR390_ID_REG 0x06
#define LTR390_STATUS_REG 0x07
#define LTR390_INT_CFG_REG 0x19
#define LTR390_INT_PERSIST_CFG_REG 0x1A

#define LTR390_ALS_DATA_LB_REG 0x0D
#define LTR390_ALS_DATA_MB_REG 0x0E
#define LTR390_ALS_DATA_HB_REG 0x0F

#define LTR390_UVS_DATA_LB_REG 0x10
#define LTR390_UVS_DATA_MB_REG 0x11
#define LTR390_UVS_DATA_HB_REG 0x12

#define LTR390_THRES_HIGH_LB_REG 0x21
#define LTR390_THRES_HIGH_MB_REG 0x22
#define LTR390_THRES_HIGH_HB_REG 0x23

#define LTR390_THRES_LOW_LB_REG 0x24
#define LTR390_THRES_LOW_MB_REG 0x25
#define LTR390_THRES_LOW_HB_REG 0x26

#define LTR390_RESET_COMMAND 0b00010000

typedef enum {
    LTR390_CTRL_SOFT_RESET_MASK = (1 << 4),
    LTR390_CTRL_MODE_MASK = (1 << 3),
    LTR390_CTRL_ENABLE_MASK = (1 << 1)
} ltr390_MainCtrlMasks_t;

typedef enum {
    LTR390_MEAS_CFG_RES_MASK = 0b01110000,
    LTR390_MEAS_CFG_MEAS_RATE_MASK = 0b00000111
} ltr390_MeasCfgMasks_t;

#define LTR390_GAIN_CFG_MASK 0b00000111

typedef enum {
    LTR390_ID_PART_ID_MASK = 0b11110000,
    LTR390_ID_REV_ID_MASK = 0b00001111
} ltr390_IdMasks_t;

typedef enum {
    LTR390_STATUS_POWER_ON_FLAG_MASK = (1 << 5),
    LTR390_STATUS_INT_FLAG_MASK = (1 << 4),
    LTR390_STATUS_DATA_NEW_FLAG_MASK = (1 << 3)
} ltr390_StatusMasks_t;

typedef enum {
    LTR390_INT_CFG_SOURCE_MASK = 0b00110000,
    LTR390_INT_CFG_ENABLE = (1 << 2)
} ltr390_IntCfgMasks_t;

#define LTR390_INT_PRESIST_CFG_MASK 0b11110000

#define LTR390_DATA_HB_MASK 0b00001111

typedef enum {
    LTR390_RES_20BIT = (0 << 4),
    LTR390_RES_19BIT = (1 << 4),
    LTR390_RES_18BIT = (2 << 4),
    LTR390_RES_17BIT = (3 << 4),
    LTR390_RES_16BIT = (4 << 4),
    LTR390_RES_13BIT = (5 << 4)
} ltr390_Resolution_t;

#define LTR390_DEFAULT_RESOLUTION LTR390_RES_18BIT_VALUE

typedef enum {
    LTR390_RES_20BIT_VALUE = 20,
    LTR390_RES_19BIT_VALUE = 19,
    LTR390_RES_18BIT_VALUE = 18,
    LTR390_RES_17BIT_VALUE = 17,
    LTR390_RES_16BIT_VALUE = 16,
    LTR390_RES_13BIT_VALUE = 13
} ltr390_ResolutionValue_t;

#define LTR390_INT_TIME_DIVISOR 100000.0f

typedef enum {
    LTR390_RES_20BIT_INT_TIME_US = 400000, // 400 ms
    LTR390_RES_19BIT_INT_TIME_US = 200000, // 200 ms
    LTR390_RES_18BIT_INT_TIME_US = 100000, // 100 ms
    LTR390_RES_17BIT_INT_TIME_US = 50000,  // 50 ms
    LTR390_RES_16BIT_INT_TIME_US = 25000,  // 25 ms
    LTR390_RES_13BIT_INT_TIME_US = 3125    // 3.125 ms
} ltr390_IntegrationTime_t;

typedef enum {
    LTR390_MEAS_RATE_25MS = 0,
    LTR390_MEAS_RATE_50MS = 1,
    LTR390_MEAS_RATE_100MS = 2,
    LTR390_MEAS_RATE_200MS = 3,
    LTR390_MEAS_RATE_500MS = 4,
    LTR390_MEAS_RATE_1000MS = 5,
    LTR390_MEAS_RATE_2000MS = 6,
    LTR390_MEAS_RATE_2000MS_ALT = 7
} ltr390_MeasRate_t;

#define LTR390_DEFAULT_MEAS_RATE LTR390_MEAS_RATE_100MS

typedef enum {
    LTR390_GAIN_1 = 0,
    LTR390_GAIN_3 = 1,
    LTR390_GAIN_6 = 2,
    LTR390_GAIN_9 = 3,
    LTR390_GAIN_18 = 4
} ltr390_Gain_t;

#define LTR390_DEFAULT_GAIN LTR390_GAIN_3

typedef enum {
    LTR390_GAIN_1_VALUE = 1,
    LTR390_GAIN_3_VALUE = 3,
    LTR390_GAIN_6_VALUE = 6,
    LTR390_GAIN_9_VALUE = 9,
    LTR390_GAIN_18_VALUE = 18
} ltr390_GainValue_t;

typedef enum {
    LTR390_ALS_MODE = false,
    LTR390_UVS_MODE = true
} ltr390_Mode_t;

#define LTR390_DEFAULT_MODE LTR390_ALS_MODE

typedef struct {
    ltr390_Mode_t mode;
    ltr390_Resolution_t res;
    ltr390_MeasRate_t measRate;
    ltr390_Gain_t gain;
} ltr390_Config_t;

typedef struct {
    i2c_inst_t *i2c;
    uint8_t i2cAddress;
    ltr390_Config_t config;
} ltr390_t;

static inline ltr390_IntegrationTime_t ltr390_get_integration_time(ltr390_Resolution_t resolution);
static inline ltr390_GainValue_t ltr390_get_gain_value(ltr390_Gain_t gain);
static inline ltr390_ResolutionValue_t ltr390_get_res_value(ltr390_Resolution_t resolution);
static inline float ltr390_calculate_lux(uint32_t als, ltr390_IntegrationTime_t intTime,
                                         ltr390_GainValue_t gain, float wfac);
static inline float ltr390_calculate_uvi(uint32_t uvs, ltr390_ResolutionValue_t resValue,
                                         ltr390_GainValue_t gain, float wfac);
#endif
