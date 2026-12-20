/* MEMBER 4: Weather Alert Generation */
#include <stdio.h>
#include "weather.h"

/* Demonstration thresholds only; not official weather-warning standards. */
#define HIGH_TEMPERATURE_C 40.0f
#define HIGH_HUMIDITY_PERCENT 85.0f
#define HEAVY_RAINFALL_MM 50.0f
#define HIGH_WIND_SPEED_KMH 60.0f

void generateWeatherAlerts(const WeatherRecord records[], int count) {
    int i, alertCount = 0;

    if (count == 0) {
        printf("\\nNo records available for alert checking.\\n");
        return;
    }

    printf("\\n--- Weather Alerts ---\\n");
    for (i = 0; i < count; i++) {
        int found = 0;
        printf("%s - %s: ", records[i].date, records[i].location);

        if (records[i].temperature >= HIGH_TEMPERATURE_C) {
            printf("[HIGH TEMPERATURE] ");
            found = 1;
        }
        if (records[i].humidity >= HIGH_HUMIDITY_PERCENT) {
            printf("[HIGH HUMIDITY] ");
            found = 1;
        }
        if (records[i].rainfall >= HEAVY_RAINFALL_MM) {
            printf("[HEAVY RAINFALL] ");
            found = 1;
        }
        if (records[i].wind_speed >= HIGH_WIND_SPEED_KMH) {
            printf("[HIGH WIND SPEED] ");
            found = 1;
        }

        if (found) {
            printf("\\n");
            alertCount++;
        } else {
            printf("No threshold alert.\\n");
        }
    }

    printf("Records with alerts: %d\\n", alertCount);
}