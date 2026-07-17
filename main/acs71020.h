#ifndef ACS71020_H
#define ACS71020_H

#include <stdint.h>
#include <stdbool.h>
#include "driver/i2c_master.h"
#include "esp_err.h"

/*=============================================================
 * Device Address
 *============================================================*/
#define ACS71020_ADDR         0x61

/*=============================================================
 * Register Map
 *============================================================*/
#define REG_20    0x20 // RMS Voltage and RMS Current
#define REG_21    0x21 // Active Power
#define REG_22    0x22 // Apparent Power
#define REG_23    0x23 // Reactive Power
#define REG_24    0x24 // Power Factor
#define REG_25    0x25
#define REG_26    0x26
#define REG_27    0x27
#define REG_28    0x28
#define REG_29    0x29
#define REG_2A    0x2A
#define REG_2B    0x2B
#define REG_2C    0x2C
#define REG_2D    0x2D // Status Register
#define REG_2E    0x2E
#define REG_2F    0x2F
#define REG_30    0x30

/*=============================================================
 * Conversion Constants
 * NOTE: Calibrate these values based on your custom PCB 
 * voltage divider resistors and chip amperage variant.
 *============================================================*/
#define ACS_VOLTAGE_RANGE     611.386f
#define ACS_CURRENT_RANGE     90.0f

/*=============================================================
 * Register 0x20 Layout (VRMS and IRMS)
 *============================================================*/
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t vrms      : 15; // Bits 14:0  (Unsigned Fraction)
        uint32_t reserved1 : 1;  // Bit 15
        uint32_t irms      : 15; // Bits 30:16 (Unsigned Fraction)
        uint32_t reserved2 : 1;  // Bit 31
    } bits;
} ACS_REG20;

/*=============================================================
 * Register 0x21 Layout (Active Power)
 *============================================================*/
typedef union
{
    uint32_t all;
    struct
    {
        int32_t pactive   : 17; // Bits 16:0 (Signed 17-bit Two's Complement)
        uint32_t reserved : 15; // Bits 31:17
    } bits;
} ACS_REG21;

/*=============================================================
 * Register 0x22 Layout (Apparent Power)
 *============================================================*/
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t papparent : 17; // Bits 16:0 (Unsigned Fraction)
        uint32_t reserved  : 15; // Bits 31:17
    } bits;
} ACS_REG22;

/*=============================================================
 * Register 0x23 Layout (Reactive Power)
 *============================================================*/
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t pimag    : 17; // Bits 16:0 (Unsigned Magnitude)
        uint32_t reserved : 15; // Bits 31:17
    } bits;
} ACS_REG23;

/*=============================================================
 * Register 0x24 Layout (Power Factor)
 *============================================================*/
typedef union
{
    uint32_t all;
    struct
    {
        int32_t pfactor   : 11; // Bits 10:0 (Signed 11-bit Two's Complement)
        uint32_t reserved : 21; // Bits 31:11
    } bits;
} ACS_REG24;

/*=============================================================
 * Measurement Structure
 *============================================================*/
typedef struct
{
    float voltage;
    float current;
    float activePower;
    float reactivePower;
    float apparentPower;
    float powerFactor;
} ACS71020_Data;

/*=============================================================
 * Function Prototypes
 *============================================================*/
esp_err_t ACS71020_Init(i2c_master_bus_handle_t bus);
esp_err_t ACS71020_ReadRegister(uint8_t reg, uint32_t *value);
esp_err_t ACS71020_WriteRegister(uint8_t reg, uint32_t value);
esp_err_t ACS71020_ReadMeasurements(ACS71020_Data *data);
esp_err_t ACS71020_DumpRegisters(void);

#endif /* ACS71020_H */