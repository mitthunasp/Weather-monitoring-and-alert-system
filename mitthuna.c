/* MEMBER 1: Weather Data Collection and Validation */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "weather.h"

static float readNumber(const char *prompt, float min, float max) {
    char line[100], *end;
    float value;
    while (1) {
        printf("%s", prompt);
        if (!fgets(line, sizeof(line), stdin)) return min;
        value = strtof(line, &end);
        while (*end == ' ' || *end == '\t' || *end == '\n') end++;
        if (end != line && *end == '\0' && value >= min && value <= max)
            return value;
        printf("Invalid input. Enter a value from %.1f to %.1f.\\n", min, max);
    }
}

int collectWeatherData(WeatherRecord *record) {
    if (record == NULL) return 0;

    printf("\\n--- Add Weather Reading ---\\n");
    printf("Date (YYYY-MM-DD): ");
    if (!fgets(record->date, sizeof(record->date), stdin)) return 0;
    record->date[strcspn(record->date, "\\n")] = '\\0';

    if (strlen(record->date) != 10 ||
        record->date[4] != '-' || record->date[7] != '-') {
        printf("Invalid date format. Use YYYY-MM-DD.\\n");
        return 0;
    }

    printf("Location: ");
    if (!fgets(record->location, sizeof(record->location), stdin)) return 0;
    record->location[strcspn(record->location, "\\n")] = '\\0';
    if (record->location[0] == '\\0') {
        printf("Location cannot be empty.\\n");
        return 0;
    }

    record->temperature = readNumber("Temperature (C, -50 to 60): ", -50, 60);
    record->humidity = readNumber("Humidity (%, 0 to 100): ", 0, 100);
    record->rainfall = readNumber("Rainfall (mm, 0 to 1000): ", 0, 1000);
    record->wind_speed = readNumber("Wind speed (km/h, 0 to 300): ", 0, 300);

    printf("Weather data collected and validated.\\n");
    return 1;
}
