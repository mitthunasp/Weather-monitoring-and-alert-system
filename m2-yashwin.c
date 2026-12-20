/* MEMBER 2: Weather Data Storage, Retrieval and Display */
#include <stdio.h>
#include "weather.h"

int loadWeatherData(WeatherRecord records[], int capacity) {
    FILE *fp = fopen(DATA_FILE, "r");
    char line[256];
    int count = 0;

    if (fp == NULL) return 0;
    (void)fgets(line, sizeof(line), fp); /* Skip CSV header */

    while (count < capacity && fgets(line, sizeof(line), fp)) {
        WeatherRecord r;
        if (sscanf(line, "%10[^,],%49[^,],%f,%f,%f,%f",
                   r.date, r.location, &r.temperature, &r.humidity,
                   &r.rainfall, &r.wind_speed) == 6) {
            records[count++] = r;
        }
    }
    fclose(fp);
    return count;
}

int saveWeatherData(const WeatherRecord records[], int count) {
    FILE *fp = fopen(DATA_FILE, "w");
    int i;
    if (fp == NULL) {
        printf("Unable to open %s for saving.\\n", DATA_FILE);
        return 0;
    }

    fprintf(fp, "Date,Location,Temperature_C,Humidity_Percent,Rainfall_mm,WindSpeed_kmh\\n");
    for (i = 0; i < count; i++) {
        fprintf(fp, "%s,%s,%.2f,%.2f,%.2f,%.2f\\n",
                records[i].date, records[i].location,
                records[i].temperature, records[i].humidity,
                records[i].rainfall, records[i].wind_speed);
    }
    fclose(fp);
    return 1;
}

void displayWeatherData(const WeatherRecord records[], int count) {
    int i;
    if (count == 0) {
        printf("\\nNo weather records found.\\n");
        return;
    }

    printf("\\n%-12s %-18s %9s %10s %10s %11s\\n",
           "Date", "Location", "Temp(C)", "Humidity", "Rain(mm)", "Wind(km/h)");
    printf("------------------------------------------------------------------------\\n");
    for (i = 0; i < count; i++) {
        printf("%-12s %-18.18s %9.1f %9.1f%% %10.1f %11.1f\\n",
               records[i].date, records[i].location,
               records[i].temperature, records[i].humidity,
               records[i].rainfall, records[i].wind_speed);
    }
}