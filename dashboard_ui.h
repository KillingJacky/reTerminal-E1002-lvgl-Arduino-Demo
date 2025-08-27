#ifndef DASHBOARD_UI_H
#define DASHBOARD_UI_H

#include <lvgl.h>

// 6-color e-paper color definitions (RGB888 format)
#define EPAPER_BLACK 0x000000   // Primary text and borders
#define EPAPER_WHITE 0xFFFFFF   // Background
#define EPAPER_RED 0xFF0000     // Warning indicators and alerts
#define EPAPER_GREEN 0x00FF00   // Status indicators and RPM gauge
#define EPAPER_BLUE 0x0000FF    // Speed gauge and information
#define EPAPER_YELLOW 0xFFFF00  // Highlights and secondary indicators

// Dashboard layout parameters
#define GAUGE_SIZE 160          // Main gauge size
#define SMALL_GAUGE_SIZE 80     // Secondary gauge size
#define GAUGE_CENTER_X_LEFT 200
#define GAUGE_CENTER_X_RIGHT 600
#define GAUGE_CENTER_Y 180      // Move gauges up for better layout

// UI Component sizes
#define PANEL_PADDING 15        // Inner padding for panels
#define INFO_PANEL_HEIGHT 60    // Height for information panels
#define BORDER_WIDTH 2          // Border thickness
#define CORNER_RADIUS 8         // Corner roundness

// Function declarations
void create_dashboard_ui(void);
void update_speed_gauge(int speed);
void update_rpm_gauge(int rpm);
void update_fuel_level(int percentage);    // 0-100%
void update_engine_temp(int temperature);   // in Celsius
void update_gear_position(char gear);       // P, R, N, D, 1, 2, etc.
void update_odometer(long distance);        // in kilometers
void set_warning_indicator(uint8_t indicator_id, bool state); // Various warning lights

#endif