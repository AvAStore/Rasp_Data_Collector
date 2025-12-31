#ifndef NEOGPS_H
#define NEOGPS_H

#include <stdint.h>
#include <stdbool.h>
#include "string.h"
#include "stdlib.h"
#include "pico/time.h"

typedef struct {
    // Time & date
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint8_t day;
    uint8_t month;
    uint16_t year;

    // Fix info
    bool fix_valid;
    uint8_t fix_quality;     // 0=no fix, 1=GPS fix
    uint8_t fix_type;        // 1=no fix, 2=2D, 3=3D
    uint8_t satellites;

    // Position
    double latitude;         // decimal degrees
    double longitude;        // decimal degrees
    float altitude;          // meters

    // Accuracy
    float hdop;
    float vdop;
    float pdop;

    // Motion
    float speed_knots;
    float speed_kmh;
    float course_deg;

    // Timing
    uint32_t last_fix_ms;    // system time when last fix received
    uint32_t fix_age_ms;     // age of fix

} gps_data_t;

extern gps_data_t gps;

void gps_process_sentence(char *sentence);
void parse_gpgsa(char *s);
void parse_gpgga(char *s);
void parse_gprmc(char *s);
double nmea_to_decimal(const char *coord, char hemi);
bool nmea_checksum_valid(const char *sentence);

#endif
