#ifndef BMP280_H
#define BMP280_H

#include <stdint.h>
#include "hardware/i2c.h"
#include "FreeRTOS.h"
#include "task.h"

typedef struct {
    uint16_t dig_T1;
    int16_t  dig_T2;
    int16_t  dig_T3;

    uint16_t dig_P1;
    int16_t  dig_P2;
    int16_t  dig_P3;
    int16_t  dig_P4;
    int16_t  dig_P5;
    int16_t  dig_P6;
    int16_t  dig_P7;
    int16_t  dig_P8;
    int16_t  dig_P9;
} bmp280_calib_t;

void bmp280_init(i2c_inst_t *i2c, uint8_t addr);
void bmp280_read_calibration(i2c_inst_t *i2c, uint8_t addr);
void bmp280_read_raw(i2c_inst_t *i2c, uint8_t addr,
                     int32_t *adc_T, int32_t *adc_P);
int32_t bmp280_compensate_T(int32_t adc_T);
uint32_t bmp280_compensate_P(int32_t adc_P);

#endif