/* MEMBER 5: System Integration and Weather Report
   This file contains main() and connects the four member modules. */
#include <stdio.h>
#include <stdlib.h>
#include "weather.h"

static void displayMenu(void) {
    printf("\\n===========================================\\n");
    printf("     WEATHER MONITORING AND ALERT SYSTEM\\n");
    printf("===========================================\\n");
    printf("1. Add weather reading\\n");
    printf("2. View saved weather records\\n");
    printf("3. Analyse weather data\\n");
    printf("4. Generate weather alerts\\n");
    printf("5. Display latest weather summary\\n");
    printf("0. Exit\\n");
    printf("Enter choice: ");
}

static void displayLatestSummary(const WeatherRecord records[], int count) {
    const WeatherRecord *r;
    if (count == 0) {
        printf("\\nNo weather data available.\\n");
        return;
    }

    r = &records[count - 1];
    printf("\\n--- Latest Weather Summary ---\\n");
    printf("Date        : %s\\n", r->date);
    printf("Location    : %s\\n", r->location);
    printf("Temperature : %.1f C\\n", r->temperature);
    printf("Humidity    : %.1f %%\\n", r->humidity);
    printf("Rainfall    : %.1f mm\\n", r->rainfall);
    printf("Wind speed  : %.1f km/h\\n", r->wind_speed);
}

void runSystem(void) {
    WeatherRecord records[MAX_RECORDS];
    char input[32];
    int count = loadWeatherData(records, MAX_RECORDS);
    int choice;

    printf("Loaded %d saved record(s).\\n", count);

    while (1) {
        displayMenu();
        if (fgets(input, sizeof(input), stdin) == NULL) break;
        choice = atoi(input);

        switch (choice) {
            case 1:
                if (count >= MAX_RECORDS) {
                    printf("Maximum record capacity reached.\\n");
                } else {
                    WeatherRecord newRecord;
                    if (collectWeatherData(&newRecord)) {
                        records[count++] = newRecord;
                        if (saveWeatherData(records, count))
                            printf("Record saved successfully.\\n");
                        else
                            printf("Could not save record to file.\\n");
                    }
                }
                break;
            case 2:
                displayWeatherData(records, count);
                break;
            case 3:
                analyseWeather(records, count);
                break;
            case 4:
                generateWeatherAlerts(records, count);
                break;
            case 5:
                displayLatestSummary(records, count);
                break;
            case 0:
                printf("Exiting Weather Monitoring and Alert System.\\n");
                return;
            default:
                printf("Invalid choice. Select a number from 0 to 5.\\n");
        }
    }
}

int main(void) {
    runSystem();
    return 0;
}