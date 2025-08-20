#include "hardware/i2c.h"
#include "ltr390_private.h"
#include "pico/stdlib.h"
#include "sensor/ltr390.h"
#include <math.h>
#include <string.h>

bool ltr390_init_struct(ltr390_t *ltr390, i2c_inst_t *i2c, uint8_t i2cAddress, ltr390_Config_t *config, bool check) {
    if (!ltr390 || !i2c)
        return false;

    ltr390->i2c = i2c;
    ltr390->i2cAddress = i2cAddress;

    if (!config)
        return true;

    if (check) {
        // TODO: Implement check default
    }
    else {
        ltr390->config.mode = config->mode;
        ltr390->config.res = config->res;
        ltr390->config.measRate = config->measRate;
        ltr390->config.gain = config->gain;
    }
    return true;
}

bool ltr390_soft_reset(ltr390_t *ltr390) {
    if (!ltr390)
        return false;

    uint8_t buffer = LTR390_RESET_COMMAND;
    if (!ltr390_write_register(ltr390, LTR390_CTRL_REG, &buffer))
        return false;

    ltr390->config.mode = LTR390_DEFAULT_MODE;
    ltr390->config.res = LTR390_DEFAULT_RESOLUTION;
    ltr390->config.measRate = LTR390_DEFAULT_MEAS_RATE;
    ltr390->config.gain = LTR390_DEFAULT_GAIN;

    return true;
}

bool ltr390_write_register(ltr390_t *ltr390, uint8_t reg, uint8_t data) {
    if (!ltr390)
        return false;

    uint8_t buffer[2] = {reg, data};
    if (i2c_write_blocking(ltr390->i2c, ltr390->i2cAddress, buffer, 2, false) != 2)
        return false;

    return true;
}

bool ltr390_read_register(ltr390_t *ltr390, uint8_t reg, uint8_t *data) {
    if (!ltr390)
        return false;

    uint8_t buffer;

    if (i2c_write_blocking(ltr390->i2c, ltr390->i2cAddress, &reg, 1, true) != 1)
        return false;

    if (i2c_read_blocking(ltr390->i2c, ltr390->i2cAddress, &buffer, 1, false) != 1)
        return false;

    *data = buffer;

    return true;
}

bool ltr390_read_20bits_reg(ltr390_t *ltr390, uint8_t startReg, uint32_t *data) {
    if (!ltr390 || !data)
        return false;

    uint8_t buffer[3];

    if (!ltr390_read_register(ltr390, startReg, &buffer[0]))
        return false;
    if (!ltr390_read_register(ltr390, startReg + 1, &buffer[1]))
        return false;
    if (!ltr390_read_register(ltr390, startReg + 2, &buffer[2]))
        return false;

    buffer[2] &= LTR390_DATA_HB_MASK;

    *data = ((uint32_t)buffer[2] << 16) | ((uint32_t)buffer[1] << 8) | buffer[0];

    return true;
}

/* bool ltr390_write_20bits_reg(ltr390_t *ltr390, uint8_t startReg, uint32_t data) { */
/*     uint8_t buffer[3]; */

/*     buffer[0] = data & 0xFF; */
/*     buffer[1] = (data >> 8) & 0xFF; */
/*     buffer[2] = (data >> 16) & 0x0F; */
/*     buffer[2] &= LTR390_DATA_HB_MASK; */

/*     if (!ltr390_write_register(ltr390, startReg, buffer[0])) */
/*         return false; */
/*     if (!ltr390_write_register(ltr390, startReg+1, buffer[1])) */
/*         return false; */
/*     if (!ltr390_write_register(ltr390, startReg+2, buffer[2])) */
/*         return false; */

/*     return true; */
/* } */

static inline ltr390_IntegrationTime_t ltr390_get_integration_time(ltr390_Resolution_t resolution) {
    switch (resolution) {
        case LTR390_RES_20BIT:
            return LTR390_RES_20BIT_INT_TIME_US;
        case LTR390_RES_19BIT:
            return LTR390_RES_19BIT_INT_TIME_US;
        case LTR390_RES_18BIT:
            return LTR390_RES_18BIT_INT_TIME_US;
        case LTR390_RES_17BIT:
            return LTR390_RES_17BIT_INT_TIME_US;
        case LTR390_RES_16BIT:
            return LTR390_RES_16BIT_INT_TIME_US;
        case LTR390_RES_13BIT:
            return LTR390_RES_13BIT_INT_TIME_US;
        default:
            return 0;
    }
}

static inline ltr390_GainValue_t ltr390_get_gain_value(ltr390_Gain_t gain) {
    switch (gain) {
        case LTR390_GAIN_1:
            return LTR390_GAIN_1_VALUE;
        case LTR390_GAIN_3:
            return LTR390_GAIN_3_VALUE;
        case LTR390_GAIN_6:
            return LTR390_GAIN_6_VALUE;
        case LTR390_GAIN_9:
            return LTR390_GAIN_9_VALUE;
        case LTR390_GAIN_18:
            return LTR390_GAIN_18_VALUE;
        default:
            return 0;
    }
}

static inline ltr390_ResolutionValue_t ltr390_get_res_value(ltr390_Resolution_t resolution) {
    switch (resolution) {
        case LTR390_RES_20BIT:
            return LTR390_RES_20BIT_VALUE;
        case LTR390_RES_19BIT:
            return LTR390_RES_19BIT_VALUE;
        case LTR390_RES_18BIT:
            return LTR390_RES_18BIT_VALUE;
        case LTR390_RES_17BIT:
            return LTR390_RES_17BIT_VALUE;
        case LTR390_RES_16BIT:
            return LTR390_RES_16BIT_VALUE;
        case LTR390_RES_13BIT:
            return LTR390_RES_13BIT_VALUE;
        default:
            return 0;
    }
}

static inline float ltr390_calculate_lux(uint32_t als, ltr390_IntegrationTime_t intTime,
                                         ltr390_GainValue_t gain, float wfac) {
    intTime /= LTR390_INT_TIME_DIVISOR;
    return 0.6f * als / (gain * intTime) * wfac;
}

static inline float ltr390_calculate_uvi(uint32_t uvs, ltr390_ResolutionValue_t resValue,
                                         ltr390_GainValue_t gain, float wfac) {
    return uvs / ((gain / 18.0f) * (pow(2, resValue) / pow(2, 20)) * LTR390_UVI_SENSITIVITY) * wfac;
}
