#include "acs71020.h"
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include "esp_log.h"

static const char *TAG = "ACS71020";

/*------------------------------------------------------------*/
/* Driver Handle                                              */
/*------------------------------------------------------------*/
static i2c_master_dev_handle_t acs_dev = NULL;

/*------------------------------------------------------------*/
/* Initialize Device                                          */
/*------------------------------------------------------------*/
esp_err_t ACS71020_Init(i2c_master_bus_handle_t bus)
{
    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address  = ACS71020_ADDR,
        .scl_speed_hz    = 100000,
    };

    return i2c_master_bus_add_device(bus, &dev_cfg, &acs_dev);
}

/*------------------------------------------------------------*/
/* Read Register (32-bit, Little Endian)                      */
/*------------------------------------------------------------*/
esp_err_t ACS71020_ReadRegister(uint8_t reg, uint32_t *value)
{
    if (acs_dev == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    uint8_t rx[4];
    esp_err_t ret = i2c_master_transmit_receive(
        acs_dev,
        &reg,
        1,
        rx,
        4,
        100
    );

    if (ret != ESP_OK) {
        return ret;
    }

    /* Assemble bytes in Little Endian format */
    *value = ((uint32_t)rx[0])
           | ((uint32_t)rx[1] << 8)
           | ((uint32_t)rx[2] << 16)
           | ((uint32_t)rx[3] << 24);

    return ESP_OK;
}

/*------------------------------------------------------------*/
/* Write Register (32-bit, Little Endian)                     */
/*------------------------------------------------------------*/
esp_err_t ACS71020_WriteRegister(uint8_t reg, uint32_t value)
{
    if (acs_dev == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    uint8_t tx[5];
    tx[0] = reg;
    tx[1] = (uint8_t)(value & 0xFF);
    tx[2] = (uint8_t)((value >> 8) & 0xFF);
    tx[3] = (uint8_t)((value >> 16) & 0xFF);
    tx[4] = (uint8_t)((value >> 24) & 0xFF);

    return i2c_master_transmit(acs_dev, tx, sizeof(tx), 100);
}

/*------------------------------------------------------------*/
/* Read All Measurements                                      */
/*------------------------------------------------------------*/
esp_err_t ACS71020_ReadMeasurements(ACS71020_Data *data)
{
    if (data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    uint32_t value;
    esp_err_t ret;

    ACS_REG20 reg20;
    ACS_REG21 reg21;
    ACS_REG22 reg22;
    ACS_REG23 reg23;
    ACS_REG24 reg24;

    /*================ Register 0x20 (Voltage & Current) =================*/
    ret = ACS71020_ReadRegister(REG_20, &value);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to read Register 0x20");
        return ret;
    }
    reg20.all = value;
    data->voltage = ((float)reg20.bits.vrms / 32768.0f) * ACS_VOLTAGE_RANGE;
    data->current = ((float)reg20.bits.irms / 16384.0f) * ACS_CURRENT_RANGE;

    /*================ Register 0x21 (Active Power) =====================*/
    ret = ACS71020_ReadRegister(REG_21, &value);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to read Register 0x21");
        return ret;
    }
    reg21.all = value;
    /* Automatic sign extension from 17-bit to 32-bit signed float */
    data->activePower = ((float)reg21.bits.pactive / 32768.0f) * ACS_VOLTAGE_RANGE * ACS_CURRENT_RANGE;

    /*================ Register 0x22 (Apparent Power) ===================*/
    ret = ACS71020_ReadRegister(REG_22, &value);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to read Register 0x22");
        return ret;
    }
    reg22.all = value;
    data->apparentPower = ((float)reg22.bits.papparent / 32768.0f) * ACS_VOLTAGE_RANGE * ACS_CURRENT_RANGE;

    /*================ Register 0x23 (Reactive Power) ===================*/
    ret = ACS71020_ReadRegister(REG_23, &value);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to read Register 0x23");
        return ret;
    }
    reg23.all = value;
    data->reactivePower = ((float)reg23.bits.pimag / 32768.0f) * ACS_VOLTAGE_RANGE * ACS_CURRENT_RANGE;

    /*================ Register 0x24 (Power Factor) =====================*/
    ret = ACS71020_ReadRegister(REG_24, &value);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to read Register 0x24");
        return ret;
    }
    reg24.all = value;
    /* Automatic sign extension from 11-bit to 32-bit signed float */
    data->powerFactor = (float)reg24.bits.pfactor / 512.0f;

    return ESP_OK;
}

/*------------------------------------------------------------*/
/* Dump Registers for Debugging                               */
/*------------------------------------------------------------*/
esp_err_t ACS71020_DumpRegisters(void)
{
    uint32_t value;

    ESP_LOGI(TAG, " ");
    ESP_LOGI(TAG, "==============================================");
    ESP_LOGI(TAG, "      ACS71020 REGISTER DUMP");
    ESP_LOGI(TAG, "==============================================");

    for (uint8_t reg = REG_20; reg <= REG_30; reg++) {
        if (ACS71020_ReadRegister(reg, &value) == ESP_OK) {
            ESP_LOGI(TAG, "Register 0x%02X = 0x%08" PRIX32, reg, value);

            /* Decode Status Flags on Register 0x2D */
            if (reg == REG_2D) {
                ESP_LOGI(TAG, "  |-- Zero Crossing : %s", (value & (1 << 0)) ? "YES" : "NO");
                ESP_LOGI(TAG, "  |-- Fault         : %s", (value & (1 << 1)) ? "YES" : "NO");
                ESP_LOGI(TAG, "  |-- Fault Latched : %s", (value & (1 << 2)) ? "YES" : "NO");
                ESP_LOGI(TAG, "  |-- Over Voltage  : %s", (value & (1 << 3)) ? "YES" : "NO");
                ESP_LOGI(TAG, "  |-- Under Voltage : %s", (value & (1 << 4)) ? "YES" : "NO");
                ESP_LOGI(TAG, "  |-- Critical Lag  : %s", (value & (1 << 5)) ? "YES" : "NO");
                ESP_LOGI(TAG, "  |-- Pwr Consumed  : %s", (value & (1 << 6)) ? "YES" : "NO");
            }
        } else {
            ESP_LOGE(TAG, "Failed to Read Register 0x%02X", reg);
        }
    }

    ESP_LOGI(TAG, "==============================================");
    return ESP_OK;
}