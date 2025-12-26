#include "bmp280.h"

static bmp280_calib_t calib;
static int32_t t_fine;

void bmp280_init(i2c_inst_t *i2c, uint8_t addr){

    uint8_t data[6]; // Buffer for Pressure (3 bytes) and Temp (3 bytes)

    uint8_t buffer[2];
    // Set masurment

    buffer[0] = 0xE0;
    buffer[1] = 0xB6;
    i2c_write_blocking(i2c, addr, buffer, 2, false);
    vTaskDelay(pdMS_TO_TICKS(10));

    /* config register (0xF5)
    * t_sb   = 125 ms (010)
    * filter = IIR x4 (100)
    * spi_en = 0
    * 010 100 0 = 0b0101 0000 = 0x50
    */
    buffer[0] = 0xF5;
    buffer[1] = 0x50;
    i2c_write_blocking(i2c, addr, buffer, 2, false);
    vTaskDelay(pdMS_TO_TICKS(10));

    /* ctrl_meas register (0xF4)
    * osrs_t = x1  (001)
    * osrs_p = x4  (011)
    * mode   = normal (11)
    * 001 011 11 = 0b0010 1111 = 0x2F
    */
    buffer[0] = 0xF4;
    buffer[1] = 0x2F;
    i2c_write_blocking(i2c, addr, buffer, 2, false);
    vTaskDelay(pdMS_TO_TICKS(10));

    bmp280_read_calibration(i2c, addr);
}

void bmp280_read_calibration(i2c_inst_t *i2c, uint8_t addr)
{
    uint8_t reg = 0x88;
    uint8_t buf[24];

    i2c_write_blocking(i2c, addr, &reg, 1, true);
    i2c_read_blocking(i2c, addr, buf, 24, false);

    calib.dig_T1 = (uint16_t)(buf[1] << 8 | buf[0]);
    calib.dig_T2 = (int16_t) (buf[3] << 8 | buf[2]);
    calib.dig_T3 = (int16_t) (buf[5] << 8 | buf[4]);

    calib.dig_P1 = (uint16_t)(buf[7] << 8 | buf[6]);
    calib.dig_P2 = (int16_t) (buf[9] << 8 | buf[8]);
    calib.dig_P3 = (int16_t) (buf[11]<< 8 | buf[10]);
    calib.dig_P4 = (int16_t) (buf[13]<< 8 | buf[12]);
    calib.dig_P5 = (int16_t) (buf[15]<< 8 | buf[14]);
    calib.dig_P6 = (int16_t) (buf[17]<< 8 | buf[16]);
    calib.dig_P7 = (int16_t) (buf[19]<< 8 | buf[18]);
    calib.dig_P8 = (int16_t) (buf[21]<< 8 | buf[20]);
    calib.dig_P9 = (int16_t) (buf[23]<< 8 | buf[22]);
}

void bmp280_read_raw(i2c_inst_t *i2c, uint8_t addr,
                     int32_t *adc_T, int32_t *adc_P)
{
    uint8_t reg = 0xF7;
    uint8_t buf[6];

    i2c_write_blocking(i2c, addr, &reg, 1, true);
    i2c_read_blocking(i2c, addr, buf, 6, false);

    *adc_P = ((int32_t)buf[0] << 12) |
             ((int32_t)buf[1] << 4)  |
             (buf[2] >> 4);

    *adc_T = ((int32_t)buf[3] << 12) |
             ((int32_t)buf[4] << 4)  |
             (buf[5] >> 4);
}

int32_t bmp280_compensate_T(int32_t adc_T)
{
    int32_t var1, var2, T;

    var1 = ((((adc_T >> 3) - ((int32_t)calib.dig_T1 << 1))) *
            ((int32_t)calib.dig_T2)) >> 11;

    var2 = (((((adc_T >> 4) - ((int32_t)calib.dig_T1)) *
              ((adc_T >> 4) - ((int32_t)calib.dig_T1))) >> 12) *
            ((int32_t)calib.dig_T3)) >> 14;

    t_fine = var1 + var2;
    T = (t_fine * 5 + 128) >> 8;

    return T;
}

uint32_t bmp280_compensate_P(int32_t adc_P)
{
    int64_t var1, var2, p;

    var1 = ((int64_t)t_fine) - 128000;
    var2 = var1 * var1 * calib.dig_P6;
    var2 = var2 + ((var1 * calib.dig_P5) << 17);
    var2 = var2 + ((int64_t)calib.dig_P4 << 35);

    var1 = ((var1 * var1 * calib.dig_P3) >> 8) +
           ((var1 * calib.dig_P2) << 12);

    var1 = (((((int64_t)1) << 47) + var1) * calib.dig_P1) >> 33;

    if (var1 == 0) return 0; // avoid divide-by-zero

    p = 1048576 - adc_P;
    p = (((p << 31) - var2) * 3125) / var1;

    var1 = (calib.dig_P9 * (p >> 13) * (p >> 13)) >> 25;
    var2 = (calib.dig_P8 * p) >> 19;

    p = ((p + var1 + var2) >> 8) + ((int64_t)calib.dig_P7 << 4);

    return (uint32_t)p;
}
