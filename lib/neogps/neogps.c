#include "neogps.h"
#include "neogps.h"

gps_data_t gps;


void gps_process_sentence(char *sentence)
{
    if (!nmea_checksum_valid(sentence))
        return;
    if (strstr(sentence, "$GPRMC"))
        parse_gprmc(sentence);
    else if (strstr(sentence, "$GPGGA"))
        parse_gpgga(sentence);
    else if (strstr(sentence, "$GPGSA"))
        parse_gpgsa(sentence);
}


bool nmea_checksum_valid(const char *sentence)
{
    if (sentence[0] != '$') return false;

    uint8_t checksum = 0;
    const char *p = sentence + 1;

    while (*p && *p != '*') {
        checksum ^= *p++;
    }

    if (*p != '*') return false;

    uint8_t received = strtol(p + 1, NULL, 16);
    return checksum == received;
}

double nmea_to_decimal(const char *coord, char hemi)
{
    double val = atof(coord);
    int degrees = (int)(val / 100);
    double minutes = val - (degrees * 100);

    double decimal = degrees + (minutes / 60.0);

    if (hemi == 'S' || hemi == 'W')
        decimal = -decimal;

    return decimal;
}

void parse_gprmc(char *s)
{
    char *tok;

    tok = strtok(s, ",");           // $GPRMC
    tok = strtok(NULL, ",");        // time
    gps.hour   = (tok[0]-'0')*10 + (tok[1]-'0');
    gps.minute = (tok[2]-'0')*10 + (tok[3]-'0');
    gps.second = (tok[4]-'0')*10 + (tok[5]-'0');

    tok = strtok(NULL, ",");        // status
    gps.fix_valid = (tok[0] == 'A');

    tok = strtok(NULL, ",");        // lat
    char lat[16]; strcpy(lat, tok);
    tok = strtok(NULL, ",");        // N/S
    gps.latitude = nmea_to_decimal(lat, tok[0]);

    tok = strtok(NULL, ",");        // lon
    char lon[16]; strcpy(lon, tok);
    tok = strtok(NULL, ",");        // E/W
    gps.longitude = nmea_to_decimal(lon, tok[0]);

    tok = strtok(NULL, ",");        // speed knots
    gps.speed_knots = atof(tok);
    gps.speed_kmh = gps.speed_knots * 1.852f;

    tok = strtok(NULL, ",");        // course
    gps.course_deg = atof(tok);

    tok = strtok(NULL, ",");        // date
    gps.day   = (tok[0]-'0')*10 + (tok[1]-'0');
    gps.month = (tok[2]-'0')*10 + (tok[3]-'0');
    gps.year  = 2000 + (tok[4]-'0')*10 + (tok[5]-'0');

    gps.last_fix_ms = to_ms_since_boot(get_absolute_time());
}

void parse_gpgga(char *s)
{
    char *tok;

    strtok(s, ",");                 // $GPGGA
    strtok(NULL, ",");              // time
    strtok(NULL, ",");              // lat
    strtok(NULL, ",");              // N/S
    strtok(NULL, ",");              // lon
    strtok(NULL, ",");              // E/W

    tok = strtok(NULL, ",");        // fix quality
    gps.fix_quality = atoi(tok);

    tok = strtok(NULL, ",");        // satellites
    gps.satellites = atoi(tok);

    tok = strtok(NULL, ",");        // HDOP
    gps.hdop = atof(tok);

    tok = strtok(NULL, ",");        // altitude
    gps.altitude = atof(tok);
}

void parse_gpgsa(char *s)
{
    char *tok;
    strtok(s, ",");                 // $GPGSA
    strtok(NULL, ",");              // mode

    tok = strtok(NULL, ",");        // fix type
    gps.fix_type = atoi(tok);

    for (int i = 0; i < 12; i++)
        strtok(NULL, ",");

    gps.pdop = atof(strtok(NULL, ","));
    gps.hdop = atof(strtok(NULL, ","));
    gps.vdop = atof(strtok(NULL, ","));
}
