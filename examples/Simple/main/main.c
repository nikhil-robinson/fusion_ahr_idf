#include "fusion.h"
#include <stdbool.h>
#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define SAMPLE_PERIOD (0.01f) // replace this with actual sample period

#define TAG "ahrs"

void app_main(void)
{
    FusionAhrs ahrs;
    FusionAhrsInitialise(&ahrs);

    while (true)
    {                                                          // this loop should repeat each time new gyroscope data is available
        const FusionVector gyroscope = {0.0f, 0.0f, 0.0f};     // replace this with actual gyroscope data in degrees/s
        const FusionVector accelerometer = {0.0f, 0.0f, 1.0f}; // replace this with actual accelerometer data in g

        FusionAhrsUpdateNoMagnetometer(&ahrs, gyroscope, accelerometer, SAMPLE_PERIOD);

        const FusionEuler euler = FusionQuaternionToEuler(FusionAhrsGetQuaternion(&ahrs));

        ESP_LOGI(TAG,"Roll %0.1f, Pitch %0.1f, Yaw %0.1f\n", euler.angle.roll, euler.angle.pitch, euler.angle.yaw);
        vTaskDelay(1);
    }
}
