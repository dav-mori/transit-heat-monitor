#include "bme.h"
#include "common.h"

// debugging
#include "print.h"

#define RES_HEAT_RANGE_OFFSET (4)
#define RES_HEAT_RANGE_BITMASK (3U << RES_HEAT_RANGE_OFFSET)
#define GAS_MEASURE_BIT_POSITION (6)
#define NEW_DATA_BIT_POSITION (7)
#define I2C_BME_DATA_BURST_READ (17)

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

/*

The following was AI generated because rewriting the same exact code just to change a register and look it up would have been really painful. 

The section is just the get_X functions. I wrote everything else. 

*/

/* =========================================================================
 * Temperature Calibration Helpers (Table 13)
 * ========================================================================= */

static uint16_t get_par_t1(I2C_HandleTypeDef *hi2c1) {
    uint8_t *lsb_data = malloc(1);
    i2c_read(hi2c1, 0xE9, lsb_data, 1); /* Read par_t1 LSB from reg 0xE9 */
    uint8_t data_lsb = *lsb_data;
    free(lsb_data);

    uint8_t *msb_data = malloc(1);
    i2c_read(hi2c1, 0xEA, msb_data, 1); /* Read par_t1 MSB from reg 0xEA */
    uint8_t data_msb = *msb_data;
    free(msb_data);

    return (uint16_t)(((uint16_t)data_msb << BYTE) | data_lsb);
}

static int16_t get_par_t2(I2C_HandleTypeDef *hi2c1) {
    uint8_t *lsb_data = malloc(1);
    i2c_read(hi2c1, 0x8A, lsb_data, 1); /* Read par_t2 LSB from reg 0x8A */
    uint8_t data_lsb = *lsb_data;
    free(lsb_data);

    uint8_t *msb_data = malloc(1);
    i2c_read(hi2c1, 0x8B, msb_data, 1); /* Read par_t2 MSB from reg 0x8B */
    uint8_t data_msb = *msb_data;
    free(msb_data);

    return (int16_t)(((uint16_t)data_msb << BYTE) | data_lsb);
}

static int8_t get_par_t3(I2C_HandleTypeDef *hi2c1) {
    uint8_t *data = malloc(1);
    i2c_read(hi2c1, 0x8C, data, 1); /* Read par_t3 from reg 0x8C */
    uint8_t par_t3 = *data;
    free(data);

    return (int8_t)par_t3;
}

/* =========================================================================
 * Pressure Calibration Helpers (Table 14)
 * ========================================================================= */

static uint16_t get_par_p1(I2C_HandleTypeDef *hi2c1) {
    uint8_t *lsb_data = malloc(1);
    i2c_read(hi2c1, 0x8E, lsb_data, 1); /* Read par_p1 LSB from reg 0x8E */
    uint8_t data_lsb = *lsb_data;
    free(lsb_data);

    uint8_t *msb_data = malloc(1);
    i2c_read(hi2c1, 0x8F, msb_data, 1); /* Read par_p1 MSB from reg 0x8F */
    uint8_t data_msb = *msb_data;
    free(msb_data);

    return (uint16_t)(((uint16_t)data_msb << BYTE) | data_lsb);
}

static int16_t get_par_p2(I2C_HandleTypeDef *hi2c1) {
    uint8_t *lsb_data = malloc(1);
    i2c_read(hi2c1, 0x90, lsb_data, 1); /* Read par_p2 LSB from reg 0x90 */
    uint8_t data_lsb = *lsb_data;
    free(lsb_data);

    uint8_t *msb_data = malloc(1);
    i2c_read(hi2c1, 0x91, msb_data, 1); /* Read par_p2 MSB from reg 0x91 */
    uint8_t data_msb = *msb_data;
    free(msb_data);

    return (int16_t)(((uint16_t)data_msb << BYTE) | data_lsb);
}

static int8_t get_par_p3(I2C_HandleTypeDef *hi2c1) {
    uint8_t *data = malloc(1);
    i2c_read(hi2c1, 0x92, data, 1); /* Read par_p3 from reg 0x92 */
    uint8_t par_p3 = *data;
    free(data);

    return (int8_t)par_p3;
}

static int16_t get_par_p4(I2C_HandleTypeDef *hi2c1) {
    uint8_t *lsb_data = malloc(1);
    i2c_read(hi2c1, 0x94, lsb_data, 1); /* Read par_p4 LSB from reg 0x94 */
    uint8_t data_lsb = *lsb_data;
    free(lsb_data);

    uint8_t *msb_data = malloc(1);
    i2c_read(hi2c1, 0x95, msb_data, 1); /* Read par_p4 MSB from reg 0x95 */
    uint8_t data_msb = *msb_data;
    free(msb_data);

    return (int16_t)(((uint16_t)data_msb << BYTE) | data_lsb);
}

static int16_t get_par_p5(I2C_HandleTypeDef *hi2c1) {
    uint8_t *lsb_data = malloc(1);
    i2c_read(hi2c1, 0x96, lsb_data, 1); /* Read par_p5 LSB from reg 0x96 */
    uint8_t data_lsb = *lsb_data;
    free(lsb_data);

    uint8_t *msb_data = malloc(1);
    i2c_read(hi2c1, 0x97, msb_data, 1); /* Read par_p5 MSB from reg 0x97 */
    uint8_t data_msb = *msb_data;
    free(msb_data);

    return (int16_t)(((uint16_t)data_msb << BYTE) | data_lsb);
}

static int8_t get_par_p6(I2C_HandleTypeDef *hi2c1) {
    uint8_t *data = malloc(1);
    i2c_read(hi2c1, 0x99, data, 1); /* Read par_p6 from reg 0x99 */
    uint8_t par_p6 = *data;
    free(data);

    return (int8_t)par_p6;
}

static int8_t get_par_p7(I2C_HandleTypeDef *hi2c1) {
    uint8_t *data = malloc(1);
    i2c_read(hi2c1, 0x98, data, 1); /* Read par_p7 from reg 0x98 */
    uint8_t par_p7 = *data;
    free(data);

    return (int8_t)par_p7;
}

static int16_t get_par_p8(I2C_HandleTypeDef *hi2c1) {
    uint8_t *lsb_data = malloc(1);
    i2c_read(hi2c1, 0x9C, lsb_data, 1); /* Read par_p8 LSB from reg 0x9C */
    uint8_t data_lsb = *lsb_data;
    free(lsb_data);

    uint8_t *msb_data = malloc(1);
    i2c_read(hi2c1, 0x9D, msb_data, 1); /* Read par_p8 MSB from reg 0x9D */
    uint8_t data_msb = *msb_data;
    free(msb_data);

    return (int16_t)(((uint16_t)data_msb << BYTE) | data_lsb);
}

static int16_t get_par_p9(I2C_HandleTypeDef *hi2c1) {
    uint8_t *lsb_data = malloc(1);
    i2c_read(hi2c1, 0x9E, lsb_data, 1); /* Read par_p9 LSB from reg 0x9E */
    uint8_t data_lsb = *lsb_data;
    free(lsb_data);

    uint8_t *msb_data = malloc(1);
    i2c_read(hi2c1, 0x9F, msb_data, 1); /* Read par_p9 MSB from reg 0x9F */
    uint8_t data_msb = *msb_data;
    free(msb_data);

    return (int16_t)(((uint16_t)data_msb << BYTE) | data_lsb);
}

static uint8_t get_par_p10(I2C_HandleTypeDef *hi2c1) {
    uint8_t *data = malloc(1);
    i2c_read(hi2c1, 0xA0, data, 1); /* Read par_p10 from reg 0xA0 */
    uint8_t par_p10 = *data;
    free(data);

    return par_p10;
}

/* =========================================================================
 * Humidity Calibration Helpers (Table 15)
 * ========================================================================= */

static uint16_t get_par_h1(I2C_HandleTypeDef *hi2c1) {
    uint8_t *lsb_data = malloc(1);
    i2c_read(hi2c1, 0xE2, lsb_data, 1); /* Read par_h1 LSB from reg 0xE2<3:0> */
    uint8_t data_lsb = (*lsb_data) & 0x0F;
    free(lsb_data);

    uint8_t *msb_data = malloc(1);
    i2c_read(hi2c1, 0xE3, msb_data, 1); /* Read par_h1 MSB from reg 0xE3 */
    uint8_t data_msb = *msb_data;
    free(msb_data);

    return (uint16_t)(((uint16_t)data_msb << 4) | data_lsb);
}

static uint16_t get_par_h2(I2C_HandleTypeDef *hi2c1) {
    uint8_t *lsb_data = malloc(1);
    i2c_read(hi2c1, 0xE2, lsb_data, 1); /* Read par_h2 LSB from reg 0xE2<7:4> */
    uint8_t data_lsb = ((*lsb_data) >> 4) & 0x0F;
    free(lsb_data);

    uint8_t *msb_data = malloc(1);
    i2c_read(hi2c1, 0xE1, msb_data, 1); /* Read par_h2 MSB from reg 0xE1 */
    uint8_t data_msb = *msb_data;
    free(msb_data);

    return (uint16_t)(((uint16_t)data_msb << 4) | data_lsb);
}

static int8_t get_par_h3(I2C_HandleTypeDef *hi2c1) {
    uint8_t *data = malloc(1);
    i2c_read(hi2c1, 0xE4, data, 1); /* Read par_h3 from reg 0xE4 */
    uint8_t par_h3 = *data;
    free(data);

    return (int8_t)par_h3;
}

static int8_t get_par_h4(I2C_HandleTypeDef *hi2c1) {
    uint8_t *data = malloc(1);
    i2c_read(hi2c1, 0xE5, data, 1); /* Read par_h4 from reg 0xE5 */
    uint8_t par_h4 = *data;
    free(data);

    return (int8_t)par_h4;
}

static int8_t get_par_h5(I2C_HandleTypeDef *hi2c1) {
    uint8_t *data = malloc(1);
    i2c_read(hi2c1, 0xE6, data, 1); /* Read par_h5 from reg 0xE6 */
    uint8_t par_h5 = *data;
    free(data);

    return (int8_t)par_h5;
}

static uint8_t get_par_h6(I2C_HandleTypeDef *hi2c1) {
    uint8_t *data = malloc(1);
    i2c_read(hi2c1, 0xE7, data, 1); /* Read par_h6 from reg 0xE7 */
    uint8_t par_h6 = *data;
    free(data);

    return par_h6;
}

static int8_t get_par_h7(I2C_HandleTypeDef *hi2c1) {
    uint8_t *data = malloc(1);
    i2c_read(hi2c1, 0xE8, data, 1); /* Read par_h7 from reg 0xE8 */
    uint8_t par_h7 = *data;
    free(data);

    return (int8_t)par_h7;
}

/* =========================================================================
 * Field 0 Gas Range Helper (Table 17)
 * ========================================================================= */

static uint8_t get_gas_range_f0(I2C_HandleTypeDef *hi2c1) {
    uint8_t *data = malloc(1);
    i2c_read(hi2c1, 0x2D, data, 1); /* Read Field 0 gas_range from reg 0x2D<3:0> */
    uint8_t gas_range = (*data) & 0x0F;
    free(data);

    return gas_range;
}


static void configure_reg(I2C_HandleTypeDef *hi2c1, uint8_t data, bme_register_e bme_reg, uint8_t bit_start, uint8_t bit_end) {
    uint8_t* reg_segment = malloc(1);
    i2c_read(hi2c1, bme_reg, reg_segment, 1);
    uint8_t reg_edit = *reg_segment;
    free(reg_segment);

    // create the bitmask
    uint8_t reg_bitmask = make_mask_u8(bit_start, bit_end);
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

bool bme_init(I2C_HandleTypeDef *hi2c1, settings_s settings, UART_HandleTypeDef *hlpuart1) {
    // read the chip ID register
    uint8_t* data = malloc(1);
    i2c_read(hi2c1, CHIP_ID, data, I2C_MEMADD_SIZE_8BIT);
    if (*data != CHIP_ID_VERIFICATION_VALUE) {
        return false;
    }

    // get settings data
    uint8_t amb_temp = settings.amb_temp;
    uint8_t target_temp = settings.target_temp;
    reg_config_s humid_os = settings.humid_os;
    reg_config_s temp_pressure_os = settings.temp_pressure_os;
    reg_config_s gas_wait = settings.gas_wait;
    reg_config_s gas_heat = settings.gas_heat;
    reg_config_s nb_conv = settings.nb_conv;
    reg_config_s run_gas = settings.run_gas;

    // configure temperature, pressure, and humidity oversampling settings

    // /* HUMID RMW */
    configure_reg(hi2c1, humid_os.data, humid_os.reg, humid_os.start_bit, humid_os.end_bit);

    /* TEMP PRESSURE RMW */
    configure_reg(hi2c1, temp_pressure_os.data, temp_pressure_os.reg, temp_pressure_os.start_bit, temp_pressure_os.end_bit);

    /* GAS WAIT 0 */ // Note that in the future, this could be expanded to parallel mode, which means using more registers and changing this struct
    configure_reg(hi2c1, gas_wait.data, gas_wait.reg, gas_wait.start_bit, gas_wait.end_bit);

    /* RES HEAT 0 */ // Similar potential as GAS WAIT 0
    uint8_t res_heat = calculate_res_heat(hi2c1, target_temp, amb_temp);
    gas_heat.data = res_heat;

    configure_reg(hi2c1, gas_heat.data, gas_heat.reg, gas_heat.start_bit, gas_heat.end_bit);

    /* NB_CONV */
    configure_reg(hi2c1, nb_conv.data, nb_conv.reg, nb_conv.start_bit, nb_conv.end_bit);

    /* RUN GAS */
    configure_reg(hi2c1, run_gas.data, run_gas.reg, run_gas.start_bit, run_gas.end_bit);

    return true;
}

static void trigger_forced_mode_measurement(I2C_HandleTypeDef *hi2c1) {
    configure_reg(hi2c1, 0b01, TEMP_PRESSURE_OVERSAMPLING_CONTROL, 0, 1);
}

bool read_data(I2C_HandleTypeDef *hi2c1, bme_data_s* data, UART_HandleTypeDef *hlpuart1) {

#define MEASURE_STATUS_BYTE_INDEX       (0)
#define PRESSURE_BYTE_INDEX_START       (2)
#define TEMP_BYTE_INDEX_START           (5)
#define HUMID_BYTE_INDEX_START          (8)
#define GAS_BYTE_INDEX_START            (15)

    trigger_forced_mode_measurement(hi2c1);

    // check that you can read data
    uint8_t* bme_data = malloc(I2C_BME_DATA_BURST_READ);
    i2c_read(hi2c1, MEASURE_STATUS, bme_data, I2C_BME_DATA_BURST_READ);

    // for (size_t i = 0; i < I2C_BME_DATA_BURST_READ; i++) {
    //     uint8_t register_number = MEASURE_STATUS + i;
    //     print_hex(hlpuart1, "Contents of register ", NO_NEW_LINE, register_number, 2);
    //     print(hlpuart1, ": ", NO_NEW_LINE);
    //     print_binary(hlpuart1, "", NEW_LINE, bme_data[i], 8);
    // }

    // parse data

    uint32_t pressure_reading_msb = (uint32_t)(bme_data[PRESSURE_BYTE_INDEX_START]);
    uint32_t pressure_reading_lsb = (uint32_t)(bme_data[PRESSURE_BYTE_INDEX_START + 1]);
    uint32_t pressure_reading_xlsb = (uint32_t)(bme_data[PRESSURE_BYTE_INDEX_START + 2]);
    uint32_t temp_reading_msb = (uint32_t)(bme_data[TEMP_BYTE_INDEX_START]);
    uint32_t temp_reading_lsb = (uint32_t)(bme_data[TEMP_BYTE_INDEX_START + 1]);
    uint32_t temp_reading_xlsb = (uint32_t)(bme_data[TEMP_BYTE_INDEX_START + 2]);
    uint16_t humid_reading_msb = (uint16_t)(bme_data[HUMID_BYTE_INDEX_START]);
    uint16_t humid_reading_lsb = (uint16_t)(bme_data[HUMID_BYTE_INDEX_START + 1]);
    uint16_t gas_reading_msb = (uint16_t)(bme_data[GAS_BYTE_INDEX_START]);
    uint16_t gas_reading_lsb = (uint16_t)(bme_data[GAS_BYTE_INDEX_START + 1]);

    data->pressure_reading = (pressure_reading_msb << (ONE_BYTE + HALF_BYTE)) | (pressure_reading_lsb << HALF_BYTE) | (pressure_reading_xlsb >> HALF_BYTE);
    data->temp_reading = (temp_reading_msb << (ONE_BYTE + HALF_BYTE)) | (temp_reading_lsb << HALF_BYTE) | (temp_reading_xlsb >> HALF_BYTE);
    data->humid_reading = (humid_reading_msb << ONE_BYTE) | (humid_reading_lsb);
    data->gas_reading = (gas_reading_msb << 2) | (gas_reading_lsb >> (ONE_BYTE - 2));

    // print_decimal(hlpuart1, "Pressure Reading: ", NO_NEW_LINE, data->pressure_reading, THREE_DATA_BYTE);
    // print(hlpuart1, " | ", NO_NEW_LINE);

    // print_decimal(hlpuart1, "Temperature Reading: ", NO_NEW_LINE, data->temp_reading, THREE_DATA_BYTE);
    // print(hlpuart1, " | ", NO_NEW_LINE);

    // print_decimal(hlpuart1, "Humidity Reading: ", NO_NEW_LINE, data->humid_reading, TWO_DATA_BYTE);
    // print(hlpuart1, " | ", NO_NEW_LINE);

    // print_decimal(hlpuart1, "Gas Reading: ", NO_NEW_LINE, data->gas_reading, THREE_DATA_BYTE);
    // print(hlpuart1, "", NEW_LINE);

    // toggle_and_wait();

    // free pointer
    free(bme_data);

    return true;
}

/*

Note: for all these conversions, the code on the datasheet wasn't copy-able, so I asked AI through screenshots to give me the code.

*/

static void convert_temp(I2C_HandleTypeDef *hi2c1, bme_data_s* data, bme_converted_data_s* converted_data, int32_t* t_fine) {
    int32_t var1, var2, var3, temp_comp;

    uint32_t temp_adc = data->temp_reading; 
    uint16_t par_t1   = get_par_t1(hi2c1);      /* Reads par_t1: 0xE9 (LSB) / 0xEA (MSB) */
    int16_t  par_t2   = get_par_t2(hi2c1);      /* Reads par_t2: 0x8A (LSB) / 0x8B (MSB) */
    int8_t   par_t3   = get_par_t3(hi2c1);      /* Reads par_t3: 0x8C */

    var1 = ((int32_t)temp_adc >> 3) - ((int32_t)par_t1 << 1);
    var2 = (var1 * (int32_t)par_t2) >> 11;
    var3 = ((((var1 >> 1) * (var1 >> 1)) >> 12) * ((int32_t)par_t3 << 4)) >> 14;
    *t_fine = var2 + var3;
    temp_comp = ((*t_fine * 5) + 128) >> 8;

    converted_data->temp_celcius = temp_comp;
}

static void convert_pressure(I2C_HandleTypeDef *hi2c1, bme_data_s* data, bme_converted_data_s* converted_data, int32_t* t_fine) {
    int32_t var1, var2, var3;
    uint32_t press_comp;

    uint32_t press_raw = data->pressure_reading; /* Reads Field 0 press_adc: 0x1F, 0x20, 0x21<7:4> */
    uint16_t par_p1    = get_par_p1(hi2c1);       /* Reads par_p1: 0x8E (LSB) / 0x8F (MSB) */
    int16_t  par_p2    = get_par_p2(hi2c1);       /* Reads par_p2: 0x90 (LSB) / 0x91 (MSB) */
    int8_t   par_p3    = get_par_p3(hi2c1);       /* Reads par_p3: 0x92 */
    int16_t  par_p4    = get_par_p4(hi2c1);       /* Reads par_p4: 0x94 (LSB) / 0x95 (MSB) */
    int16_t  par_p5    = get_par_p5(hi2c1);       /* Reads par_p5: 0x96 (LSB) / 0x97 (MSB) */
    int8_t   par_p6    = get_par_p6(hi2c1);       /* Reads par_p6: 0x99 */
    int8_t   par_p7    = get_par_p7(hi2c1);       /* Reads par_p7: 0x98 */
    int16_t  par_p8    = get_par_p8(hi2c1);       /* Reads par_p8: 0x9C (LSB) / 0x9D (MSB) */
    int16_t  par_p9    = get_par_p9(hi2c1);       /* Reads par_p9: 0x9E (LSB) / 0x9F (MSB) */
    uint8_t  par_p10   = get_par_p10(hi2c1);      /* Reads par_p10: 0xA0 */

    var1 = ((int32_t)(*t_fine) >> 1) - 64000;
    var2 = ((((var1 >> 2) * (var1 >> 2)) >> 11) * (int32_t)par_p6) >> 2;
    var2 = var2 + ((var1 * (int32_t)par_p5) << 1);
    var2 = (var2 >> 2) + ((int32_t)par_p4 << 16);
    var1 = (((((var1 >> 2) * (var1 >> 2)) >> 13) * ((int32_t)par_p3 << 5)) >> 3) + (((int32_t)par_p2 * var1) >> 1);
    var1 = var1 >> 18;
    var1 = ((32768 + var1) * (int32_t)par_p1) >> 15;
    press_comp = 1048576 - press_raw;
    press_comp = (uint32_t)((press_comp - (var2 >> 12)) * ((uint32_t)3125));
    if (press_comp >= (1 << 30)) {
        press_comp = ((press_comp / (uint32_t)var1) << 1);
    } else {
        press_comp = ((press_comp << 1) / (uint32_t)var1);
    }
    var1 = ((int32_t)par_p9 * (int32_t)(((press_comp >> 3) * (press_comp >> 3)) >> 13)) >> 12;
    var2 = ((int32_t)(press_comp >> 2) * (int32_t)par_p8) >> 13;
    var3 = ((int32_t)(press_comp >> 8) * (int32_t)(press_comp >> 8) * (int32_t)(press_comp >> 8) * (int32_t)par_p10) >> 17;
    press_comp = (int32_t)(press_comp) + ((var1 + var2 + var3 + ((int32_t)par_p7 << 7)) >> 4);

    converted_data->pressure_pascals = press_comp;
}

static void convert_humidity(I2C_HandleTypeDef *hi2c1, bme_data_s* data, bme_converted_data_s* converted_data, UART_HandleTypeDef *hlpuart1) {
    int32_t var1, var2;
    int64_t var3, var4, var5, var6;
    int32_t temp_scaled, hum_comp;

    uint16_t hum_adc  = data->humid_reading; /* Reads Field 0 hum_adc: 0x25 (MSB) / 0x26 (LSB) */
    uint16_t par_h1   = get_par_h1(hi2c1);     /* Reads par_h1: 0xE2<3:0> (LSB) / 0xE3 (MSB) */
    uint16_t par_h2   = get_par_h2(hi2c1);     /* Reads par_h2: 0xE2<7:4> (LSB) / 0xE1 (MSB) */
    int8_t   par_h3   = get_par_h3(hi2c1);     /* Reads par_h3: 0xE4 */
    int8_t   par_h4   = get_par_h4(hi2c1);     /* Reads par_h4: 0xE5 */
    int8_t   par_h5   = get_par_h5(hi2c1);     /* Reads par_h5: 0xE6 */
    uint8_t  par_h6   = get_par_h6(hi2c1);     /* Reads par_h6: 0xE7 */
    int8_t   par_h7   = get_par_h7(hi2c1);     /* Reads par_h7: 0xE8 */

    temp_scaled = (int32_t)(converted_data->temp_celcius);
    var1 = (int32_t)hum_adc - (int32_t)((int32_t)par_h1 << 4) - (((temp_scaled * (int32_t)par_h3) / ((int32_t)100)) >> 1);
    var2 = ((int32_t)par_h2 * (((temp_scaled * (int32_t)par_h4) / ((int32_t)100)) + (((temp_scaled * ((temp_scaled * (int32_t)par_h5) / ((int32_t)100))) >> 6) / ((int32_t)100)) + ((int32_t)(1 << 14)))) >> 10;
    var3 = var1 * var2;
    var4 = (((int32_t)par_h6 << 7) + ((temp_scaled * (int32_t)par_h7) / ((int32_t)100))) >> 4;
    var5 = ((var3 >> 14) * (var3 >> 14)) >> 10;
    var6 = (var4 * var5) >> 1;
    hum_comp = (var3 + var6) >> 12;
    hum_comp = (((var3 + var6) >> 10) * ((int32_t)1000)) >> 12;

    converted_data->humid_percent = hum_comp;

//    /* Raw & calibration inputs */
//     print_decimal(hlpuart1, "HUM_ADC: ",    NO_NEW_LINE, (int32_t)hum_adc, TWO_DATA_BYTE);
//     print_decimal(hlpuart1, " | PAR_H1: ",  NO_NEW_LINE, (int32_t)par_h1, TWO_DATA_BYTE);
//     print_decimal(hlpuart1, " | PAR_H2: ",  NO_NEW_LINE, (int32_t)par_h2, TWO_DATA_BYTE);
//     print_decimal(hlpuart1, " | PAR_H3: ",  NO_NEW_LINE, (int32_t)par_h3, ONE_DATA_BYTE);
//     print_decimal(hlpuart1, " | PAR_H4: ",  NO_NEW_LINE, (int32_t)par_h4, ONE_DATA_BYTE);
//     print_decimal(hlpuart1, " | PAR_H5: ",  NO_NEW_LINE, (int32_t)par_h5, ONE_DATA_BYTE);
//     print_decimal(hlpuart1, " | PAR_H6: ",  NO_NEW_LINE, (int32_t)par_h6, ONE_DATA_BYTE);
//     print_decimal(hlpuart1, " | PAR_H7: ",  NO_NEW_LINE, (int32_t)par_h7, ONE_DATA_BYTE);
//     print_decimal(hlpuart1, " | TEMP_SC: ", NEW_LINE, temp_scaled, FOUR_DATA_BYTE);

//     /* Intermediate & final compensated values */
//     print_decimal(hlpuart1, "VAR1: ",       NO_NEW_LINE, var1, FOUR_DATA_BYTE);
//     print_decimal(hlpuart1, " | VAR2: ",     NO_NEW_LINE, var2, FOUR_DATA_BYTE);
//     print_decimal(hlpuart1, " | VAR3: ",     NO_NEW_LINE, var3, FOUR_DATA_BYTE);
//     print_decimal(hlpuart1, " | VAR4: ",     NO_NEW_LINE, var4, FOUR_DATA_BYTE);
//     print_decimal(hlpuart1, " | VAR5: ",     NO_NEW_LINE, var5, FOUR_DATA_BYTE);
//     print_decimal(hlpuart1, " | VAR6: ",     NO_NEW_LINE, var6, FOUR_DATA_BYTE);
//     print_decimal(hlpuart1, " | HUM_COMP: ", NEW_LINE, hum_comp, FOUR_DATA_BYTE);
}

static void convert_gas(I2C_HandleTypeDef *hi2c1, bme_data_s* data, bme_converted_data_s* converted_data) {
    uint16_t gas_adc   = data->gas_reading;   /* Reads Field 0 gas_adc: 0x2C ([9:2]) / 0x2D<7:6> ([1:0]) */
    uint8_t  gas_range = get_gas_range_f0(hi2c1); /* Reads Field 0 gas_range: 0x2D<3:0> */

    uint32_t var1 = UINT32_C(262144) >> gas_range;
    int32_t var2 = (int32_t)gas_adc - INT32_C(512);
    var2 *= INT32_C(3);
    var2 = INT32_C(4096) + var2;

    /* multiplying 10000 then dividing then multiplying by 100 instead of multiplying by 1000000 to prevent overflow */
    uint32_t calc_gas_res = (UINT32_C(10000) * var1) / (uint32_t)var2;
    uint32_t gas_res = calc_gas_res * 100;

    converted_data->gas_ohms = gas_res;
}

void convert_data(I2C_HandleTypeDef *hi2c1, bme_data_s* data, bme_converted_data_s* converted_data, UART_HandleTypeDef *hlpuart1) {
    int32_t t_fine = 0;

    convert_temp(hi2c1, data, converted_data, &t_fine);
    convert_pressure(hi2c1, data, converted_data, &t_fine);
    convert_humidity(hi2c1, data, converted_data, hlpuart1);
    convert_gas(hi2c1, data, converted_data);
}