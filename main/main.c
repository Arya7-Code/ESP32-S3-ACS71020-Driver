#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "acs71020.h"

#define SDA_PIN GPIO_NUM_8
#define SCL_PIN GPIO_NUM_9

static const char *TAG = "MAIN";

void app_main(void)
{
    i2c_master_bus_handle_t bus;

    i2c_master_bus_config_t cfg = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = I2C_NUM_0,
        .scl_io_num = SCL_PIN,
        .sda_io_num = SDA_PIN,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = false, // Assumes hardware pull-ups on the Peppermint PCB
    };

    // Initialize the I2C Master Bus
    ESP_ERROR_CHECK(i2c_new_master_bus(&cfg, &bus));

    // Initialize the ACS71020 Device Handle
    ESP_ERROR_CHECK(ACS71020_Init(bus));
    ESP_LOGI(TAG, "ACS71020 Initialized Successfully.");

    // Perform a single register dump at boot time to verify sensor configuration state
    ACS71020_DumpRegisters();

    ACS71020_Data data;
    TickType_t last_wakeup_time = xTaskGetTickCount();

    while (1) 
    {
        esp_err_t ret = ACS71020_ReadMeasurements(&data);

        if (ret == ESP_OK) 
        {
            ESP_LOGI(TAG, "------------------------------------");
            ESP_LOGI(TAG, "      ACS71020 METROLOGY DATA       ");
            ESP_LOGI(TAG, "------------------------------------");
            ESP_LOGI(TAG, "Voltage RMS      : %.2f V",   data.voltage);
            ESP_LOGI(TAG, "Current RMS      : %.2f A",   data.current);
            ESP_LOGI(TAG, "Active Power     : %.2f W",   data.activePower);
            ESP_LOGI(TAG, "Reactive Power   : %.2f VAR", data.reactivePower);
            ESP_LOGI(TAG, "Apparent Power   : %.2f VA",  data.apparentPower);
            ESP_LOGI(TAG, "Power Factor     : %.3f",     data.powerFactor);
            ESP_LOGI(TAG, "------------------------------------");
        } 
        else 
        {
            ESP_LOGE(TAG, "Metrology Read Failed! I2C Error Code: 0x%X (%s)", ret, esp_err_to_name(ret));
        }

        // Use vTaskDelayUntil to ensure highly consistent 1-second sampling spacing
        vTaskDelayUntil(&last_wakeup_time, pdMS_TO_TICKS(1000));
    }
}