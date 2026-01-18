#include "hardware/i2c.h"
#include "ltr390_private.h"
#include "pico/stdlib.h"
#include "sensor/ltr390.h"
#include <math.h>
#include <string.h>

bool ltr390_init_struct(ltr390_t *ltr390, i2c_inst_t *i2c, uint8_t i2cAddress,
                        uint32_t baudrate, ltr390_Config_t *config, bool check) {
    if (!ltr390 || !i2c)
        return false;

    ltr390->i2c = i2c;
    ltr390->i2cAddress = i2cAddress;
    ltr390->baudrate = baudrate;
    ltr390->config.wfac = 1.0f;

    if (!config)
        return true;

    if (check) {
        if (!ltr390_read_mode(ltr390, &ltr390->config.mode))
            return false;
        if (!ltr390_read_resolution(ltr390, &ltr390->config.res))
            return false;
        if (!ltr390_read_meas_rate(ltr390, &ltr390->config.measRate))
            return false;
        if (!ltr390_read_gain(ltr390, &ltr390->config.gain))
            return false;
        if (!ltr390_is_enabled(ltr390, &ltr390->config.enabled))
            return false;
    }
    else {
        ltr390->config.mode = config->mode;
        ltr390->config.res = config->res;
        ltr390->config.measRate = config->measRate;
        ltr390->config.gain = config->gain;
        ltr390->config.enabled = config->enabled;
        ltr390->config.wfac = config->wfac;
    }
    return true;
}

bool ltr390_soft_reset(ltr390_t *ltr390) {
    if (!ltr390)
        return false;

    uint8_t buffer = LTR390_RESET_COMMAND;
    ltr390_write_register(ltr390, LTR390_CTRL_REG, buffer, false);
    sleep_ms(20);
    i2c_deinit(ltr390->i2c);
    i2c_init(ltr390->i2c, ltr390->baudrate);

    ltr390->config.mode = LTR390_DEFAULT_MODE;
    ltr390->config.res = LTR390_DEFAULT_RESOLUTION;
    ltr390->config.measRate = LTR390_DEFAULT_MEAS_RATE;
    ltr390->config.gain = LTR390_DEFAULT_GAIN;
    ltr390->config.enabled = false;
    /* ltr390->config.wfac = 1; */

    return true;
}

bool ltr390_set_mode(ltr390_t *ltr390, ltr390_Mode_t mode) {
    if (!ltr390)
        return false;

    uint8_t buffer = 0;
    if (ltr390->config.enabled)
        buffer = LTR390_CTRL_ENABLE_MASK;

    if (mode)
        buffer |= LTR390_CTRL_MODE_MASK;

    if (!ltr390_write_register(ltr390, LTR390_CTRL_REG, buffer, false))
        return false;

    if (mode)
        ltr390->config.mode = mode;

    return true;
}

bool ltr390_read_mode(const ltr390_t *ltr390, ltr390_Mode_t *mode) {
    if (!ltr390 || !mode)
        return false;

    uint8_t buffer;
    if (!ltr390_read_register(ltr390, LTR390_CTRL_REG, &buffer))
        return false;

    *mode = (buffer & LTR390_CTRL_MODE_MASK) >> 3;

    return true;
}

bool ltr390_enable(ltr390_t *ltr390, bool enable) {
    if (!ltr390)
        return false;

    uint8_t buffer = 0;
    if (ltr390->config.mode)
        buffer = LTR390_CTRL_MODE_MASK;

    if (enable)
        buffer |= LTR390_CTRL_ENABLE_MASK;

    if (!ltr390_write_register(ltr390, LTR390_CTRL_REG, buffer, false))
        return false;

    ltr390->config.enabled = enable;

    return true;
}

bool ltr390_is_enabled(const ltr390_t *ltr390, bool *enabled) {
    if (!ltr390 || !enabled)
        return false;

    uint8_t buffer;
    if (!ltr390_read_register(ltr390, LTR390_CTRL_REG, &buffer))
        return false;

    *enabled = buffer & LTR390_CTRL_ENABLE_MASK;

    return true;
}

bool ltr390_set_resolution(ltr390_t *ltr390, ltr390_Resolution_t resolution) {
    if (!ltr390)
        return false;

    uint8_t buffer;
    buffer = (uint8_t)resolution;
    buffer |= (uint8_t)ltr390->config.measRate;

    if (!ltr390_write_register(ltr390, LTR390_MEAS_CFG_REG, buffer, false))
        return false;

    ltr390->config.res = resolution;

    return true;
}

bool ltr390_read_resolution(const ltr390_t *ltr390, ltr390_Resolution_t *resolution) {
    if (!ltr390 || !resolution)
        return false;

    uint8_t buffer;
    if (!ltr390_read_register(ltr390, LTR390_MEAS_CFG_REG, &buffer))
        return false;

    *resolution = buffer & LTR390_MEAS_CFG_RES_MASK;

    return true;
}

bool ltr390_set_meas_rate(ltr390_t *ltr390, ltr390_MeasRate_t measRate) {
    if (!ltr390)
        return false;

    uint8_t buffer;
    buffer = (uint8_t)measRate;
    buffer |= (uint8_t)ltr390->config.res;

    if (!ltr390_write_register(ltr390, LTR390_MEAS_CFG_REG, buffer, false))
        return false;

    ltr390->config.measRate = measRate;

    return true;
}

bool ltr390_read_meas_rate(const ltr390_t *ltr390, ltr390_MeasRate_t *measRate) {
    if (!ltr390 || !measRate)
        return false;

    uint8_t buffer;
    if (!ltr390_read_register(ltr390, LTR390_MEAS_CFG_REG, &buffer))
        return false;

    *measRate = buffer & LTR390_MEAS_CFG_MEAS_RATE_MASK;

    return true;
}

bool ltr390_set_gain(ltr390_t *ltr390, ltr390_Gain_t gain) {
    if (!ltr390)
        return false;

    if (!ltr390_write_register(ltr390, LTR390_GAIN_CFG_REG, gain, false))
        return false;

    ltr390->config.gain = gain;

    return true;
}

bool ltr390_read_gain(const ltr390_t *ltr390, ltr390_Gain_t *gain) {
    if (!ltr390 || !gain)
        return false;

    uint8_t buffer;
    if (!ltr390_read_register(ltr390, LTR390_GAIN_CFG_REG, &buffer))
        return false;

    *gain = buffer & LTR390_GAIN_MASK;

    return true;
}

bool ltr390_read_full_id(const ltr390_t *ltr390, uint8_t *id) {
    if (!ltr390 || !id)
        return false;

    uint8_t buffer;
    if (!ltr390_read_register(ltr390, LTR390_ID_REG, &buffer))
        return false;

    *id = buffer;

    return true;
}

bool ltr390_read_id(const ltr390_t *ltr390, uint8_t *partId, uint8_t *revId) {
    if (!ltr390)
        return false;

    uint8_t buffer;
    if (!ltr390_read_register(ltr390, LTR390_ID_REG, &buffer))
        return false;

    if (partId)
        *partId = (buffer & LTR390_ID_PART_ID_MASK) >> 4;
    if (revId)
        *revId = buffer & LTR390_ID_REV_ID_MASK;

    return true;
}

bool ltr390_read_status(const ltr390_t *ltr390, bool *powerOnFlag, bool *intTriggeredFlag,
                        bool *dataReadyFlag) {
    if (!ltr390)
        return false;

    uint8_t buffer;
    if (!ltr390_read_register(ltr390, LTR390_STATUS_REG, &buffer))
        return false;

    if (powerOnFlag)
        *powerOnFlag = buffer & LTR390_STATUS_POWER_ON_FLAG_MASK;

    if (intTriggeredFlag)
        *intTriggeredFlag = buffer & LTR390_STATUS_INT_TRIGGERED_FLAG_MASK;

    if (dataReadyFlag)
        *dataReadyFlag = buffer & LTR390_STATUS_DATA_READY_FLAG_MASK;

    return true;
}

bool ltr390_read_als(const ltr390_t *ltr390, uint32_t *als) {
    if (!ltr390 || !als)
        return false;

    uint32_t buffer;
    if (!ltr390_read_20bits_reg(ltr390, LTR390_ALS_DATA_LB_REG, &buffer))
        return false;

    *als = buffer;

    return true;
}

bool ltr390_read_lux(const ltr390_t *ltr390, float *lux) {
    if (!ltr390 || !lux)
        return false;

    float buffer;
    uint32_t als;
    if (!ltr390_read_als(ltr390, &als))
        return false;

    buffer =
        ltr390_calculate_lux(als, ltr390->config.res, ltr390->config.gain, ltr390->config.wfac);
    if (buffer < 0.0f)
        return false;

    *lux = buffer;

    return true;
}

bool ltr390_read_uvs(const ltr390_t *ltr390, uint32_t *uvs) {
    if (!ltr390 || !uvs)
        return false;

    uint32_t buffer;
    if (!ltr390_read_20bits_reg(ltr390, LTR390_UVS_DATA_LB_REG, &buffer))
        return false;

    *uvs = buffer;

    return true;
}

bool ltr390_read_uvi(const ltr390_t *ltr390, float *uvi) {
    if (!ltr390 || !uvi)
        return false;

    float buffer;
    uint32_t uvs;
    if (!ltr390_read_uvs(ltr390, &uvs))
        return false;

    buffer =
        ltr390_calculate_uvi(uvs, ltr390->config.res, ltr390->config.gain, ltr390->config.wfac);
    if (buffer < 0.0f)
        return false;

    *uvi = buffer;

    return true;
}

bool ltr390_set_interrupt(const ltr390_t *ltr390, ltr390_IntSources_t source, bool enable) {
    if (!ltr390)
        return false;

    uint8_t buffer = source;
    if (enable)
        buffer |= LTR390_INT_CFG_ENABLE_MASK;

    if (!ltr390_write_register(ltr390, LTR390_INT_CFG_REG, buffer, false))
        return false;

    return true;
}

bool ltr390_read_interrupt(const ltr390_t *ltr390, ltr390_IntSources_t *source, bool *enabled) {
    if (!ltr390)
        return false;

    uint8_t buffer;
    if (!ltr390_read_register(ltr390, LTR390_INT_CFG_REG, &buffer))
        return false;

    if (source)
        *source = buffer & LTR390_INT_CFG_SOURCE_MASK;

    if (enabled)
        *enabled = buffer & LTR390_INT_CFG_ENABLE_MASK;

    return true;
}

bool ltr390_set_int_persistence(const ltr390_t *ltr390, ltr390_IntPersist_t intPersist) {
    if (!ltr390)
        return false;

    if (!ltr390_write_register(ltr390, LTR390_INT_PERSIST_CFG_REG, intPersist, false))
        return false;

    return true;
}

bool ltr390_read_int_presistence(const ltr390_t *ltr390, ltr390_IntPersist_t *intPersist) {
    if (!ltr390 || !intPersist)
        return false;

    uint8_t buffer;
    if (!ltr390_read_register(ltr390, LTR390_INT_PERSIST_CFG_REG, &buffer))
        return false;

    *intPersist = buffer & LTR390_INT_PERSIST_CFG_MASK;

    return true;
}

bool ltr390_set_int_value(const ltr390_t *ltr390, ltr390_Threshold_t thresReg, uint32_t value) {
    if (!ltr390)
        return false;

    if (!ltr390_write_20bits_reg(ltr390, thresReg, value))
        return false;

    return true;
}

bool ltr390_read_int_value(const ltr390_t *ltr390, ltr390_Threshold_t thresReg, uint32_t *value) {
    if (!ltr390 || !value)
        return false;

    uint32_t buffer;
    if (!ltr390_read_20bits_reg(ltr390, thresReg, &buffer))
        return false;

    *value = buffer;

    return true;
}

bool ltr390_set_int_lux(const ltr390_t *ltr390, ltr390_Threshold_t thresReg, float lux) {
    if (!ltr390)
        return false;

    uint32_t buffer;
    buffer =
        ltr390_calculate_als(lux, ltr390->config.res, ltr390->config.gain, ltr390->config.wfac);
    if (buffer == UINT32_ERROR)
        return false;

    if (!ltr390_set_int_value(ltr390, thresReg, buffer))
        return false;

    return true;
}

bool ltr390_read_int_lux(const ltr390_t *ltr390, ltr390_Threshold_t thresReg, float *lux) {
    if (!ltr390 || !lux)
        return false;

    uint32_t buffer;
    if (!ltr390_read_int_value(ltr390, thresReg, &buffer))
        return false;

    float bufferLux;
    bufferLux = ltr390_calculate_lux(buffer, ltr390->config.res, ltr390->config.gain, ltr390->config.wfac);
    if (bufferLux < 0.0f)
        return false;

    *lux = bufferLux;

    return true;
}

bool ltr390_set_int_uvi(const ltr390_t *ltr390, ltr390_Threshold_t thresReg, float uvi) {
    if (!ltr390)
        return false;

    uint32_t buffer;
    buffer =
        ltr390_calculate_uvs(uvi, ltr390->config.res, ltr390->config.gain, ltr390->config.wfac);
    if (buffer == UINT32_ERROR)
        return false;

    if (!ltr390_set_int_value(ltr390, thresReg, buffer))
        return false;

    return true;
}

bool ltr390_read_int_uvi(const ltr390_t *ltr390, ltr390_Threshold_t thresReg, float *uvi) {
    if (!ltr390 || !uvi)
        return false;

    uint32_t buffer;
    if (!ltr390_read_int_value(ltr390, thresReg, &buffer))
        return false;

    float bufferUvi;
    bufferUvi = ltr390_calculate_uvi(buffer, ltr390->config.res, ltr390->config.gain, ltr390->config.wfac);
    if (bufferUvi < 0.0f)
        return false;

    *uvi = bufferUvi;

    return true;
}

/* LOW LEVEL */

bool ltr390_write_register(const ltr390_t *ltr390, uint8_t reg, uint8_t data, bool nostop) {
    if (!ltr390)
        return false;

    uint8_t buffer[2] = {reg, data};
    if (i2c_write_blocking(ltr390->i2c, ltr390->i2cAddress, buffer, 2, nostop) != 2)
        return false;

    return true;
}

bool ltr390_read_register(const ltr390_t *ltr390, uint8_t reg, uint8_t *data) {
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

bool ltr390_read_20bits_reg(const ltr390_t *ltr390, uint8_t startReg, uint32_t *data) {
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

bool ltr390_write_20bits_reg(const ltr390_t *ltr390, uint8_t startReg, uint32_t data) {
    uint8_t buffer[3];

    buffer[0] = data & 0xFF;
    buffer[1] = (data >> 8) & 0xFF;
    buffer[2] = (data >> 16) & 0x0F;
    buffer[2] &= LTR390_DATA_HB_MASK;

    if (!ltr390_write_register(ltr390, startReg, buffer[0], true))
        return false;
    if (!ltr390_write_register(ltr390, startReg + 1, buffer[1], true))
        return false;
    if (!ltr390_write_register(ltr390, startReg + 2, buffer[2], false))
        return false;

    return true;
}

extern inline ltr390_IntegrationTime_t ltr390_get_integration_time(ltr390_Resolution_t resolution) {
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
            return -1;
    }
}

extern inline ltr390_GainValue_t ltr390_get_gain_value(ltr390_Gain_t gain) {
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
            return -1;
    }
}

extern inline ltr390_ResolutionValue_t ltr390_get_res_value(ltr390_Resolution_t resolution) {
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
            return -1;
    }
}

extern inline float ltr390_calculate_lux(uint32_t als, ltr390_Resolution_t res,
                                         ltr390_Gain_t gain, float wfac) {

    float intTime = (float)ltr390_get_integration_time(res) / LTR390_INT_TIME_DIVISOR;
    ltr390_GainValue_t gainValue = ltr390_get_gain_value(gain);

    if (intTime <= 0.0f || gainValue <= 0.0f)
        return -1.0f;

    if (wfac <= 0.0f)
        return -1.0f;

    return (0.6f * (float)als) / ((float)gainValue * intTime) * wfac;
}

// Formula from the datasheet sections 7.1
extern inline uint32_t ltr390_calculate_als(float lux, ltr390_Resolution_t res,
                                            ltr390_Gain_t gain, float wfac) {

    float intTime = (float)ltr390_get_integration_time(res) / LTR390_INT_TIME_DIVISOR;
    ltr390_GainValue_t gainValue = ltr390_get_gain_value(gain);

    if (intTime <= 0.0f || gainValue <= 0.0f)
        return UINT32_ERROR;

    if (lux <= 0.0f || wfac <= 0.0f)
        return UINT32_ERROR;

    return (uint32_t)roundf(((float)gainValue * intTime * lux) / (0.6f * wfac));
}

// Formula from https://github.com/adafruit/Adafruit_CircuitPython_LTR390
extern inline float ltr390_calculate_uvi(uint32_t uvs, ltr390_Resolution_t res, ltr390_Gain_t gain,
                                         float wfac) {

    ltr390_ResolutionValue_t resValue = ltr390_get_res_value(res);
    ltr390_GainValue_t gainValue = ltr390_get_gain_value(gain);

    if (resValue <= 0.0f || gainValue <= 0.0f) {
        return -1.0f;
    }

    if (wfac <= 0.0f)
        return -1.0f;

    return ((float)uvs * wfac) / ((float)gainValue * (1 << resValue) * LTR390_UVI_CONST);
}

extern inline uint32_t ltr390_calculate_uvs(float uvi, ltr390_Resolution_t res, ltr390_Gain_t gain,
                                            float wfac) {

    ltr390_ResolutionValue_t resValue = ltr390_get_res_value(res);
    ltr390_GainValue_t gainValue = ltr390_get_gain_value(gain);

    if (resValue <= 0.0f || gainValue <= 0.0f)
        return UINT32_ERROR;

    if (uvi <= 0.0f || wfac <= 0.0f)
        return UINT32_ERROR;

    return (uint32_t)roundf(((float)gainValue * (1 << resValue) * LTR390_UVI_CONST * uvi) / wfac);
}
