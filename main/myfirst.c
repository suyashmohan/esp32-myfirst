#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "ssd1306.h"
#include "font8x8_basic.h"
#include "dht.h"

#define TAG "MYFIRSTAPP"
#define DHT_GPIO GPIO_NUM_4

void app_main(void)
{
    ESP_LOGI(TAG, "Starting my first app");

    float temperature = 0;
    float humidity = 0;
    char bufferTemperature[16];
    char bufferHumidity[16];

    SSD1306_t dev;

    i2c_master_init(&dev, CONFIG_SDA_GPIO, CONFIG_SCL_GPIO, CONFIG_RESET_GPIO);
    ssd1306_init(&dev, 128, 64);
    ssd1306_clear_screen(&dev, false);
    ssd1306_contrast(&dev, 0xff);

    esp_err_t result = dht_read_float_data(DHT_TYPE_DHT11, DHT_GPIO, &humidity, &temperature);
    if (result == ESP_OK)
    {
        ESP_LOGI(TAG, "Temperature: %.1f°C, Humidity: %.1f%%", temperature, humidity);
    }
    else
    {
        ESP_LOGE(TAG, "Failed to read from sensor: %s", esp_err_to_name(result));
    }
    int lenT = snprintf(bufferTemperature, sizeof(bufferTemperature),
                       "Temp:     %.1f C",
                       temperature);
    int lenH = snprintf(bufferHumidity, sizeof(bufferHumidity),
                       "Humidity: %.1f%%",
                        humidity);


    ssd1306_display_text(&dev, 0, bufferTemperature, lenT, false);
    ssd1306_display_text(&dev, 1, bufferHumidity, lenH, false);

    vTaskDelay(3000 / portTICK_PERIOD_MS);
    esp_restart();
}
