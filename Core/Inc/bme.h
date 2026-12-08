#ifndef BME_H
#define BME_H

#include "stm32l4xx_hal.h"
#include "stdint.h"

#define BME_CHIP                    (0x76)
#define BYTE                        (8)
#define CHIP_ID_VERIFICATION_VALUE  (0x61)

typedef enum {
    SELECT_MODE = 0x75,
    VARIANT_ID = 0xF0,
    CHIP_ID = 0xD0,

    HUMID_OVERSAMPLING_CONTROL = 0x72,
    TEMP_PRESSURE_OVERSAMPLING_CONTROL = 0x74,

    GAS_WAIT_0 = 0x64,
    GAS_WAIT_1 = 0x65,
    GAS_WAIT_2 = 0x66,
    GAS_WAIT_3 = 0x67,
    GAS_WAIT_4 = 0x68,
    GAS_WAIT_5 = 0x69,
    GAS_WAIT_6 = 0x6A,
    GAS_WAIT_7 = 0x6B,
    GAS_WAIT_8 = 0x6C,
    GAS_WAIT_9 = 0x6D,

    RES_HEAT_0 = 0x5A,
    RES_HEAT_1 = 0x5B,
    RES_HEAT_2 = 0x5C,
    RES_HEAT_3 = 0x5D,
    RES_HEAT_4 = 0x5E,
    RES_HEAT_5 = 0x5F,
    RES_HEAT_6 = 0x60,
    RES_HEAT_7 = 0x61,
    RES_HEAT_8 = 0x62,
    RES_HEAT_9 = 0x63,

    CTRL_GAS_1 = 0x71,

    MEASURE_STATUS =    0x1D,
    PRESSURE_MSB =      0x1F,
    PRESSURE_LSB =      0x20,
    PRESSURE_XLSB =     0x21, 
    TEMP_MSB =          0x22,
    TEMP_LSB =          0x23,
    TEMP_XLSB =         0x24,
    HUMID_MSB =         0x25,
    HUMID_LSB =         0x26,
    GAS_R_MSB =         0x2C,
    GAS_R_LSB =         0x2D,

} bme_register_e;

typedef enum {
    FORCED,
    PARALLEL
} mode_e;

typedef struct {
    uint8_t start_bit;
    uint8_t end_bit;
    uint8_t data;
    bme_register_e reg;
} reg_config_s;

typedef struct {
    mode_e mode;
    reg_config_s humid_os;
    reg_config_s temp_pressure_os;
    reg_config_s gas_wait;
    reg_config_s gas_heat;
    reg_config_s nb_conv;
    reg_config_s run_gas;

    // both in Celsius
    uint16_t target_temp;
    uint8_t amb_temp;
} settings_s;

static const reg_config_s QUICK_START_FORCED_HUMID_OS = {
    .reg = HUMID_OVERSAMPLING_CONTROL,
    .start_bit = 0,
    .end_bit = 2,
    .data = 0b001
};

static const reg_config_s QUICK_START_FORCED_TEMP_PRESSURE_OS = {
    .reg = TEMP_PRESSURE_OVERSAMPLING_CONTROL,
    .start_bit = 2,
    .end_bit = 7,

    // 010 for temp and 101 for pressure
    .data = ((0b010) << 3) | 0b101
};

static const reg_config_s QUICK_START_FORCED_GAS_WAIT = {
    .reg = GAS_WAIT_0,
    .start_bit = 0,
    .end_bit = 7,

    // select 100 ms heat up duration
    .data = 0x59
};

static const reg_config_s QUICK_START_FORCED_GAS_HEAT = {
    .reg = RES_HEAT_0,
    .start_bit = 0,
    .end_bit = 7
};

static const reg_config_s QUICK_START_FORCED_NB_CONV = {
    .reg = CTRL_GAS_1,
    .start_bit = 0, 
    .end_bit = 3,
    .data = 0x0
};

static const reg_config_s RUN_GAS = {
    .reg = CTRL_GAS_1,
    .start_bit = 5, 
    .end_bit = 5,
    .data = 1
};

static const settings_s QUICK_START_FORCED = {
    .mode = FORCED,
    .humid_os = QUICK_START_FORCED_HUMID_OS,
    .temp_pressure_os = QUICK_START_FORCED_TEMP_PRESSURE_OS,
    .gas_wait = QUICK_START_FORCED_GAS_WAIT,
    .gas_heat = QUICK_START_FORCED_GAS_HEAT,
    .nb_conv = QUICK_START_FORCED_NB_CONV,
    .run_gas = RUN_GAS,
    .target_temp = 300,
    .amb_temp = 25
};

typedef struct {
    uint32_t pressure_reading;  // 20 bits
    uint32_t temp_reading;      // 20 bits
    uint16_t humid_reading;     // 16 bits
    uint16_t gas_reading;       // 10 bits
} bme_data_s;

typedef struct {
    uint32_t temp_celcius;
    uint32_t pressure_pascals;
    uint32_t humid_percent;
    uint32_t gas_ohms;
} bme_converted_data_s;

// Functions

bool bme_init(I2C_HandleTypeDef *hi2c1, settings_s settings, UART_HandleTypeDef *hlpuart1);
bool read_data(I2C_HandleTypeDef *hi2c1, bme_data_s* data, UART_HandleTypeDef *hlpuart1);
void convert_data(I2C_HandleTypeDef *hi2c1, bme_data_s* data, bme_converted_data_s* converted_data, UART_HandleTypeDef *hlpuart1);

#endif