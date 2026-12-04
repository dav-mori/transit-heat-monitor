#include "bme.h"

#define RES_HEAT_RANGE_OFFSET (4)
#define RES_HEAT_RANGE_BITMASK (3U << RES_HEAT_RANGE_OFFSET)

static void i2c_read(I2C_HandleTypeDef *hi2c1, bme_register_e bme_reg, uint8_t* data, uint16_t len) {
    HAL_I2C_Mem_Read(hi2c1, (uint16_t)(BME_CHIP << 1U), (uint16_t)(bme_reg), I2C_MEMADD_SIZE_8BIT, data, len, HAL_MAX_DELAY);
}

static void i2c_write(I2C_HandleTypeDef *hi2c1, bme_register_e bme_reg, uint8_t* data, uint16_t len) {
    HAL_I2C_Mem_Write(hi2c1, (uint16_t)(BME_CHIP << 1U), (uint16_t)(bme_reg), I2C_MEMADD_SIZE_8BIT, data, len, HAL_MAX_DELAY);
}

static uint8_t get_par_g1(I2C_HandleTypeDef *hi2c1) {
    uint8_t* data = malloc(1);
    i2c_read(hi2c1, 0xED, data, 1);
    uint8_t par_g1 = *data;
    free(data);
    
    return par_g1;
}

static uint16_t get_par_g2(I2C_HandleTypeDef *hi2c1) {
    uint8_t* left_data = malloc(1);
    i2c_read(hi2c1, 0xEB, left_data, 1);
    uint8_t data_msb = *left_data;
    free(left_data);

    uint8_t* right_data = malloc(1);
    i2c_read(hi2c1, 0xEC, right_data, 1);
    uint8_t data_lsb = *right_data;
    free(right_data);
    
    uint16_t combined_data = (data_msb << BYTE) | data_lsb;
    return combined_data;
}

static int8_t get_par_g3(I2C_HandleTypeDef *hi2c1) {
    uint8_t* data = malloc(1);
    i2c_read(hi2c1, 0xEE, data, 1);
    uint8_t par_g3 = *data;
    free(data);

    return (int8_t)(par_g3);
}

static uint8_t get_res_heat_range(I2C_HandleTypeDef *hi2c1) {
    uint8_t* data = malloc(1);
    i2c_read(hi2c1, 0x02, data, 1);
    uint8_t res_heat_range = *data;
    free(data);

    res_heat_range = (uint8_t)((res_heat_range & RES_HEAT_RANGE_BITMASK) >> RES_HEAT_RANGE_OFFSET);
    return res_heat_range;
}

static int8_t get_res_heat_value(I2C_HandleTypeDef *hi2c1) {
    uint8_t* data = malloc(1);
    i2c_read(hi2c1, 0x00, data, 1);
    int8_t res_heat_value = *data;
    free(data);

    return (int8_t)(res_heat_value);
}


static void configure_reg(I2C_HandleTypeDef *hi2c1, uint8_t data, bme_register_e bme_reg, uint8_t bit_start, uint8_t bit_end) {
    uint8_t* reg_segment = malloc(1);
    i2c_read(hi2c1, bme_reg, reg_segment, 1);
    uint8_t reg_edit = *reg_segment;
    free(reg_segment);

    // create the bitmask
    uint8_t reg_bitmask = 0;

    for (size_t shift = bit_end; shift >= bit_start; shift--) {
        reg_bitmask |= (1U << shift);
    }

    reg_edit &= ~(reg_bitmask);
    reg_edit |= (data << bit_start);

    i2c_write(hi2c1, bme_reg, &reg_edit, 1);
}

static uint8_t calculate_res_heat(I2C_HandleTypeDef *hi2c1, uint16_t target_temp, uint8_t amb_temp) {
    int var1, var2, var3, var4, var5;
    uint8_t res_heat_x;
    uint32_t res_heat_x100;

    uint8_t par_g1 = get_par_g1(hi2c1);
    uint16_t par_g2 = get_par_g2(hi2c1);
    int8_t par_g3 = get_par_g3(hi2c1);
    uint8_t res_heat_range = get_res_heat_range(hi2c1);
    int8_t res_heat_val = get_res_heat_value(hi2c1);

    var1 = (((int32_t)amb_temp * par_g3) / 10) << 8;
    var2 = (par_g1 + 784) * (((((par_g2 + 154009) * target_temp * 5) / 100) + 3276800) / 10);
    var3 = var1 + (var2 >> 1);
    var4 = (var3 / (res_heat_range + 4));
    var5 = (131 * res_heat_val) + 65536;
    res_heat_x100 = (int32_t)(((var4 / var5) - 250) * 34);
    res_heat_x = (uint8_t)((res_heat_x100 + 50) / 100);

    return res_heat_x;
}

bool bme_init(I2C_HandleTypeDef *hi2c1, settings_s settings) {
    // read the chip ID register
    uint8_t* data = malloc(1);
    i2c_read(hi2c1, CHIP_ID, data, I2C_MEMADD_SIZE_8BIT);
    if (*data != CHIP_ID_VERIFICATION_VALUE) {
        return false;
    }

    // // get settings data
    // uint8_t amb_temp = settings.amb_temp;
    // uint8_t target_temp = settings.target_temp;
    // reg_config_s humid_os = settings.humid_os;
    // reg_config_s temp_pressure_os = settings.temp_pressure_os;
    // reg_config_s gas_wait = settings.gas_wait;
    // reg_config_s gas_heat = settings.gas_heat;
    // reg_config_s nb_conv = settings.nb_conv;
    // reg_config_s run_gas = settings.run_gas;

    // // configure temperature, pressure, and humidity oversampling settings

    // /* HUMID RMW */
    // configure_reg(hi2c1, humid_os.data, humid_os.reg, humid_os.start_bit, humid_os.end_bit);

    // /* TEMP PRESSURE RMW */
    // configure_reg(hi2c1, temp_pressure_os.data, temp_pressure_os.reg, temp_pressure_os.start_bit, temp_pressure_os.end_bit);

    // /* GAS WAIT 0 */ // Note that in the future, this could be expanded to parallel mode, which means using more registers and changing this struct
    // configure_reg(hi2c1, gas_wait.data, gas_wait.reg, gas_wait.start_bit, gas_wait.end_bit);

    // /* RES HEAT 0 */ // Similar potential as GAS WAIT 0
    // uint8_t res_heat = calculate_res_heat(hi2c1, target_temp, amb_temp);
    // gas_heat.data = res_heat;

    // configure_reg(hi2c1, gas_heat.data, gas_heat.reg, gas_heat.start_bit, gas_heat.end_bit);

    // /* NB_CONV */
    // configure_reg(hi2c1, nb_conv.data, nb_conv.reg, nb_conv.start_bit, nb_conv.end_bit);

    // /* RUN GAS */
    // configure_reg(hi2c1, run_gas.data, run_gas.reg, run_gas.start_bit, run_gas.end_bit);

    return true;
}