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

#define LTR390_UVI_SENSITIVITY 2300.0f
#define LTR390_UVI_CONST 1.2185838e-4f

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

#define UINT32_ERROR ((uint32_t)4294967295U)

typedef enum {
    LTR390_THRES_LOW = LTR390_THRES_LOW_LB_REG,
    LTR390_THRES_HIGH = LTR390_THRES_HIGH_LB_REG
} ltr390_Threshold_t;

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
    LTR390_STATUS_INT_TRIGGERED_FLAG_MASK = (1 << 4),
    LTR390_STATUS_DATA_READY_FLAG_MASK = (1 << 3)
} ltr390_StatusMasks_t;

typedef enum {
    LTR390_INT_CFG_SOURCE_MASK = 0b00110000,
    LTR390_INT_CFG_ENABLE_MASK = (1 << 2)
} ltr390_IntCfgMasks_t;

typedef enum {
    LTR390_INT_SOURCE_ALS = (1 << 4),
    LTR390_INT_SOURCE_UVS = (3 << 4)
} ltr390_IntSources_t;

#define LTR390_INT_PERSIST_CFG_MASK 0b11110000

typedef enum {
    LTR390_INT_1_CONSECUTIVE_OUT  = (0 << 4),
    LTR390_INT_2_CONSECUTIVE_OUT  = (1 << 4),
    LTR390_INT_3_CONSECUTIVE_OUT  = (2 << 4),
    LTR390_INT_4_CONSECUTIVE_OUT  = (3 << 4),
    LTR390_INT_5_CONSECUTIVE_OUT  = (4 << 4),
    LTR390_INT_6_CONSECUTIVE_OUT  = (5 << 4),
    LTR390_INT_7_CONSECUTIVE_OUT  = (6 << 4),
    LTR390_INT_8_CONSECUTIVE_OUT  = (7 << 4),
    LTR390_INT_9_CONSECUTIVE_OUT  = (8 << 4),
    LTR390_INT_10_CONSECUTIVE_OUT = (9 << 4),
    LTR390_INT_11_CONSECUTIVE_OUT = (10 << 4),
    LTR390_INT_12_CONSECUTIVE_OUT = (11 << 4),
    LTR390_INT_13_CONSECUTIVE_OUT = (12 << 4),
    LTR390_INT_14_CONSECUTIVE_OUT = (13 << 4),
    LTR390_INT_15_CONSECUTIVE_OUT = (14 << 4),
    LTR390_INT_16_CONSECUTIVE_OUT = (15 << 4)
} ltr390_IntPersist_t;

#define LTR390_DATA_HB_MASK 0b00001111

typedef enum {
    LTR390_RES_20BIT = (0 << 4),
    LTR390_RES_19BIT = (1 << 4),
    LTR390_RES_18BIT = (2 << 4),
    LTR390_RES_17BIT = (3 << 4),
    LTR390_RES_16BIT = (4 << 4),
    LTR390_RES_13BIT = (5 << 4)
} ltr390_Resolution_t;

#define LTR390_DEFAULT_RESOLUTION LTR390_RES_18BIT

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
    LTR390_MEAS_RATE_25MS = 0U,
    LTR390_MEAS_RATE_50MS = 1U,
    LTR390_MEAS_RATE_100MS = 2U,
    LTR390_MEAS_RATE_200MS = 3U,
    LTR390_MEAS_RATE_500MS = 4U,
    LTR390_MEAS_RATE_1000MS = 5U,
    LTR390_MEAS_RATE_2000MS = 6U,
    LTR390_MEAS_RATE_2000MS_ALT = 7U
} ltr390_MeasRate_t;

#define LTR390_DEFAULT_MEAS_RATE LTR390_MEAS_RATE_100MS

#define LTR390_GAIN_MASK 0b00000111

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

typedef enum { LTR390_ALS_MODE = false, LTR390_UVS_MODE = true } ltr390_Mode_t;

#define LTR390_DEFAULT_MODE LTR390_ALS_MODE

typedef struct {
    ltr390_Mode_t mode;
    ltr390_Resolution_t res;
    ltr390_MeasRate_t measRate;
    ltr390_Gain_t gain;
    bool enabled;
    float wfac;
} ltr390_Config_t;

typedef struct {
    i2c_inst_t *i2c;
    uint8_t i2cAddress;
    uint32_t baudrate;
    ltr390_Config_t config;
} ltr390_t;

bool ltr390_init_struct(ltr390_t *ltr390, i2c_inst_t *i2c, uint8_t i2cAddress,
                        uint32_t baudrate, ltr390_Config_t *config, bool check);

bool ltr390_soft_reset(ltr390_t *ltr390);

bool ltr390_set_mode(ltr390_t *ltr390, ltr390_Mode_t mode);
bool ltr390_read_mode(const ltr390_t *ltr390, ltr390_Mode_t *mode);

bool ltr390_enable(ltr390_t *ltr390, bool enable);
bool ltr390_is_enabled(const ltr390_t *ltr390, bool *enabled);

bool ltr390_set_resolution(ltr390_t *ltr390, ltr390_Resolution_t resolution);
bool ltr390_read_resolution(const ltr390_t *ltr390, ltr390_Resolution_t *resolution);

bool ltr390_set_meas_rate(ltr390_t *ltr390, ltr390_MeasRate_t measRate);
bool ltr390_read_meas_rate(const ltr390_t *ltr390, ltr390_MeasRate_t *measRate);

bool ltr390_set_gain(ltr390_t *ltr390, ltr390_Gain_t gain);
bool ltr390_read_gain(const ltr390_t *ltr390, ltr390_Gain_t *gain);

bool ltr390_read_full_id(const ltr390_t *ltr390, uint8_t *id);
bool ltr390_read_id(const ltr390_t *ltr390, uint8_t *partId, uint8_t *revId);

bool ltr390_read_status(const ltr390_t *ltr390, bool *powerOnFlag, bool *intTriggeredFlag,
                        bool *dataReadyFlag);

bool ltr390_read_als(const ltr390_t *ltr390, uint32_t *als);
bool ltr390_read_lux(const ltr390_t *ltr390, float *lux);

bool ltr390_read_uvs(const ltr390_t *ltr390, uint32_t *uvs);
bool ltr390_read_uvi(const ltr390_t *ltr390, float *uvi);

bool ltr390_set_interrupt(const ltr390_t *ltr390, ltr390_IntSources_t source, bool enable);
bool ltr390_read_interrupt(const ltr390_t *ltr390, ltr390_IntSources_t *source, bool *enabled);

bool ltr390_set_int_persistence(const ltr390_t *ltr390, ltr390_IntPersist_t intPersist);
bool ltr390_read_int_presistence(const ltr390_t *ltr390, ltr390_IntPersist_t *intPersist);

bool ltr390_set_int_value(const ltr390_t *ltr390, ltr390_Threshold_t thresReg, uint32_t value);
bool ltr390_read_int_value(const ltr390_t *ltr390, ltr390_Threshold_t thresReg, uint32_t *value);

bool ltr390_set_int_lux(const ltr390_t *ltr390, ltr390_Threshold_t thresReg, float lux);
bool ltr390_read_int_lux(const ltr390_t *ltr390, ltr390_Threshold_t thresReg, float *lux);

bool ltr390_set_int_uvi(const ltr390_t *ltr390, ltr390_Threshold_t thresReg, float uvi);
bool ltr390_read_int_uvi(const ltr390_t *ltr390, ltr390_Threshold_t thresReg, float *uvi);
/* LOW LEVEL */
bool ltr390_write_register(const ltr390_t *ltr390, uint8_t reg, uint8_t data, bool nostop);
bool ltr390_read_register(const ltr390_t *ltr390, uint8_t reg, uint8_t *data);

bool ltr390_write_20bits_reg(const ltr390_t *ltr390, uint8_t startReg, uint32_t data);
bool ltr390_read_20bits_reg(const ltr390_t *ltr390, uint8_t startReg, uint32_t *data);

static inline ltr390_IntegrationTime_t ltr390_get_integration_time(ltr390_Resolution_t resolution);
static inline ltr390_GainValue_t ltr390_get_gain_value(ltr390_Gain_t gain);
static inline ltr390_ResolutionValue_t ltr390_get_res_value(ltr390_Resolution_t resolution);

static inline float ltr390_calculate_lux(uint32_t als, ltr390_ResolutionValue_t res,
                                         ltr390_Gain_t gain, float wfac);
static inline uint32_t ltr390_calculate_als(float lux, ltr390_ResolutionValue_t res,
                                         ltr390_Gain_t gain, float wfac);
static inline float ltr390_calculate_uvi(uint32_t uvs, ltr390_Resolution_t res, ltr390_Gain_t gain,
                                         float wfac);
static inline uint32_t ltr390_calculate_uvs(float uvi, ltr390_Resolution_t res, ltr390_Gain_t gain,
                                         float wfac);
#endif
