
/*
 * Seeed reTerminal E1002 Display Demo
 * Designed for slow-refresh 6-color e-paper display
 */

#include <TFT_eSPI.h>
#include <lvgl.h>

#include "dashboard_ui.h"
#include "e1002_display.h"

e1002_driver_t e1002_driver;

void setup()
{
    String LVGL_Arduino = "Automotive Dashboard Demo - LVGL ";
    LVGL_Arduino += String('V') + lv_version_major() + "." + lv_version_minor() +
                    "." + lv_version_patch();

    Serial.begin(115200);
    Serial.println(LVGL_Arduino);
    Serial.println("Initializing 6-color e-paper display...");

    e1002_display_init(&e1002_driver);

    Serial.println("Creating dashboard UI...");
    // Create dashboard UI
    create_dashboard_ui();

    Serial.println("Setting initial display values...");
    // Set main gauge values
    update_speed_gauge(85);    // Speed: 85 km/h
    update_rpm_gauge(2800);    // RPM: 2800

    // Set additional information
    update_fuel_level(75);     // 75% fuel remaining
    update_engine_temp(82);    // Engine temperature: 82°C
    update_gear_position('D'); // Gear position: Drive
    update_odometer(86531);    // Odometer: 86,531 km

    // Set warning indicators (example: seatbelt warning on)
    set_warning_indicator(0, true);  // Seatbelt warning
    set_warning_indicator(1, false); // Check engine (off)
    
    Serial.println("Dashboard initialization complete!");
    Serial.println("Display content updated with all parameters");
}

void loop()
{
    lv_timer_handler(); // Drive LVGL internal timers
    delay(50);          // Reduce CPU usage since frequent updates aren't needed

    // Check if display refresh is needed
    if (e1002_display_should_refresh(&e1002_driver))
    {
        Serial.println("Refreshing e-paper display...");
        e1002_display_refresh(&e1002_driver);
        Serial.println("Display refresh complete");
    }
}
