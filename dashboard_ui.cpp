#include "dashboard_ui.h"
#include <math.h>

// Helper function to create colors from hex values
static lv_color_t color_from_hex(uint32_t hex)
{
    return lv_color_make((hex >> 16) & 0xFF, (hex >> 8) & 0xFF, hex & 0xFF);
}

// Global variables to store dashboard components
static lv_obj_t *speed_gauge;
static lv_obj_t *rpm_gauge;
static lv_obj_t *speed_label;
static lv_obj_t *rpm_label;
static lv_obj_t *speed_unit_label;
static lv_obj_t *rpm_unit_label;
static lv_obj_t *fuel_label;
static lv_obj_t *temp_label;
static lv_obj_t *gear_label;
static lv_obj_t *odometer_label;
static lv_obj_t *warning_panel;
static lv_obj_t *info_panel;


void create_dashboard_ui(void)
{
    // Get screen object
    lv_obj_t *screen = lv_screen_active();

    // Set screen background color to white
    lv_obj_set_style_bg_color(screen, color_from_hex(EPAPER_WHITE), 0);

    // Create main container with border
    lv_obj_t *main_container = lv_obj_create(screen);
    lv_obj_set_size(main_container, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(main_container, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(main_container, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(main_container, BORDER_WIDTH, 0);
    lv_obj_set_style_pad_all(main_container, PANEL_PADDING, 0);

    // Create header panel
    lv_obj_t *header = lv_obj_create(main_container);
    lv_obj_set_size(header, lv_pct(100), 50);
    lv_obj_set_style_bg_color(header, color_from_hex(EPAPER_BLUE), 0);
    lv_obj_set_style_radius(header, CORNER_RADIUS, 0);
    
    // Create title with better styling
    lv_obj_t *main_title = lv_label_create(header);
    lv_label_set_text(main_title, "VEHICLE DASHBOARD");
    lv_obj_set_style_text_color(main_title, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_text_font(main_title, &lv_font_montserrat_20, 0); // Larger font
    lv_obj_center(main_title);

    // Create main gauge panel
    lv_obj_t *gauge_panel = lv_obj_create(main_container);
    lv_obj_set_size(gauge_panel, lv_pct(100), 300); // Increased height
    lv_obj_set_style_bg_color(gauge_panel, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(gauge_panel, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(gauge_panel, BORDER_WIDTH, 0);
    lv_obj_set_style_radius(gauge_panel, CORNER_RADIUS, 0);
    lv_obj_align_to(gauge_panel, header, LV_ALIGN_OUT_BOTTOM_MID, 0, PANEL_PADDING);

    // Increase gauge sizes for better visibility
    #define LARGE_GAUGE_SIZE 200  // Increased from 160 to 200
    
    // Redefine gauge positions for better layout (moved left gauge closer to left edge)
    #define LARGE_GAUGE_CENTER_X_LEFT 125 
    #define LARGE_GAUGE_CENTER_X_RIGHT 600
    #define LARGE_GAUGE_CENTER_Y 130 // Adjusted Y position for better spacing

    // Create enhanced speedometer (left side) - larger size and adjusted position
    lv_obj_t *speed_gauge_container = lv_obj_create(gauge_panel);
    lv_obj_set_size(speed_gauge_container, LARGE_GAUGE_SIZE + 50, LARGE_GAUGE_SIZE + 60);
    lv_obj_set_pos(speed_gauge_container, LARGE_GAUGE_CENTER_X_LEFT - (LARGE_GAUGE_SIZE + 50) / 2,
                   LARGE_GAUGE_CENTER_Y - (LARGE_GAUGE_SIZE + 60) / 2);
    lv_obj_set_style_bg_color(speed_gauge_container, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(speed_gauge_container, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(speed_gauge_container, 2, 0);
    lv_obj_set_style_radius(speed_gauge_container, 15, 0);

    // Speed gauge title (moved up to avoid overlap)
    lv_obj_t *speed_title = lv_label_create(speed_gauge_container);
    lv_label_set_text(speed_title, "SPEED");
    lv_obj_set_style_text_color(speed_title, color_from_hex(EPAPER_BLUE), 0);
    lv_obj_set_style_text_font(speed_title, &lv_font_montserrat_18, 0);
    lv_obj_align(speed_title, LV_ALIGN_TOP_MID, 0, -10);

    // Speed gauge background
    lv_obj_t *speed_bg = lv_obj_create(speed_gauge_container);
    lv_obj_set_size(speed_bg, LARGE_GAUGE_SIZE, LARGE_GAUGE_SIZE);
    lv_obj_center(speed_bg);
    lv_obj_set_style_bg_color(speed_bg, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(speed_bg, color_from_hex(EPAPER_BLUE), 0);
    lv_obj_set_style_border_width(speed_bg, 3, 0);
    lv_obj_set_style_radius(speed_bg, LARGE_GAUGE_SIZE / 2, 0);

    // Create enhanced tachometer (right side) - larger size
    lv_obj_t *rpm_gauge_container = lv_obj_create(gauge_panel);
    lv_obj_set_size(rpm_gauge_container, LARGE_GAUGE_SIZE + 50, LARGE_GAUGE_SIZE + 60);
    lv_obj_set_pos(rpm_gauge_container, LARGE_GAUGE_CENTER_X_RIGHT - (LARGE_GAUGE_SIZE + 50) / 2,
                   LARGE_GAUGE_CENTER_Y - (LARGE_GAUGE_SIZE + 60) / 2);
    lv_obj_set_style_bg_color(rpm_gauge_container, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(rpm_gauge_container, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(rpm_gauge_container, 2, 0);
    lv_obj_set_style_radius(rpm_gauge_container, 15, 0);

    // RPM gauge title (moved up to avoid overlap)
    lv_obj_t *rpm_title = lv_label_create(rpm_gauge_container);
    lv_label_set_text(rpm_title, "ENGINE RPM");
    lv_obj_set_style_text_color(rpm_title, color_from_hex(EPAPER_GREEN), 0);
    lv_obj_set_style_text_font(rpm_title, &lv_font_montserrat_18, 0);
    lv_obj_align(rpm_title, LV_ALIGN_TOP_MID, 0, -10);

    // RPM gauge background
    lv_obj_t *rpm_bg = lv_obj_create(rpm_gauge_container);
    lv_obj_set_size(rpm_bg, LARGE_GAUGE_SIZE, LARGE_GAUGE_SIZE);
    lv_obj_center(rpm_bg);
    lv_obj_set_style_bg_color(rpm_bg, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(rpm_bg, color_from_hex(EPAPER_GREEN), 0);
    lv_obj_set_style_border_width(rpm_bg, 3, 0);
    lv_obj_set_style_radius(rpm_bg, LARGE_GAUGE_SIZE / 2, 0);

    // Draw enhanced gauge ticks with larger fonts
    int large_radius = LARGE_GAUGE_SIZE / 2 - 3; // Account for border width
    int tick_count = 10;

    // Create gauge needles with enhanced styling
    // Speed needle
    lv_obj_t *speed_needle = lv_line_create(speed_bg);
    static lv_point_precise_t speed_needle_points[2];
    speed_needle_points[0].x = LARGE_GAUGE_SIZE / 2;
    speed_needle_points[0].y = LARGE_GAUGE_SIZE / 2;
    speed_needle_points[1].x = LARGE_GAUGE_SIZE / 2;
    speed_needle_points[1].y = LARGE_GAUGE_SIZE / 2 - (large_radius - 10);

    lv_line_set_points(speed_needle, speed_needle_points, 2);
    lv_obj_set_style_line_color(speed_needle, color_from_hex(EPAPER_RED), 0);
    lv_obj_set_style_line_width(speed_needle, 5, 0);

    // Speed center dot
    lv_obj_t *speed_center_dot = lv_obj_create(speed_bg);
    lv_obj_set_size(speed_center_dot, 16, 16);
    lv_obj_set_pos(speed_center_dot, LARGE_GAUGE_SIZE / 2 - 8, LARGE_GAUGE_SIZE / 2 - 8);
    lv_obj_set_style_bg_color(speed_center_dot, color_from_hex(EPAPER_RED), 0);
    lv_obj_set_style_border_width(speed_center_dot, 0, 0);
    lv_obj_set_style_radius(speed_center_dot, 8, 0);

    // RPM needle
    lv_obj_t *rpm_needle = lv_line_create(rpm_bg);
    static lv_point_precise_t rpm_needle_points[2];
    rpm_needle_points[0].x = LARGE_GAUGE_SIZE / 2;
    rpm_needle_points[0].y = LARGE_GAUGE_SIZE / 2;
    rpm_needle_points[1].x = LARGE_GAUGE_SIZE / 2;
    rpm_needle_points[1].y = LARGE_GAUGE_SIZE / 2 - (large_radius - 10);

    lv_line_set_points(rpm_needle, rpm_needle_points, 2);
    lv_obj_set_style_line_color(rpm_needle, color_from_hex(EPAPER_RED), 0);
    lv_obj_set_style_line_width(rpm_needle, 5, 0);

    // RPM center dot
    lv_obj_t *rpm_center_dot = lv_obj_create(rpm_bg);
    lv_obj_set_size(rpm_center_dot, 16, 16);
    lv_obj_set_pos(rpm_center_dot, LARGE_GAUGE_SIZE / 2 - 8, LARGE_GAUGE_SIZE / 2 - 8);
    lv_obj_set_style_bg_color(rpm_center_dot, color_from_hex(EPAPER_RED), 0);
    lv_obj_set_style_border_width(rpm_center_dot, 0, 0);
    lv_obj_set_style_radius(rpm_center_dot, 8, 0);

    // Create digital display labels with larger fonts
    speed_label = lv_label_create(speed_gauge_container);
    lv_label_set_text(speed_label, "0");
    lv_obj_set_style_text_color(speed_label, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_text_font(speed_label, &lv_font_montserrat_28, 0);
    lv_obj_align(speed_label, LV_ALIGN_CENTER, 0, 0);

    speed_unit_label = lv_label_create(speed_gauge_container);
    lv_label_set_text(speed_unit_label, "km/h");
    lv_obj_set_style_text_color(speed_unit_label, color_from_hex(EPAPER_BLUE), 0);
    lv_obj_set_style_text_font(speed_unit_label, &lv_font_montserrat_18, 0);
    lv_obj_align(speed_unit_label, LV_ALIGN_CENTER, 0, 30);

    rpm_label = lv_label_create(rpm_gauge_container);
    lv_label_set_text(rpm_label, "0");
    lv_obj_set_style_text_color(rpm_label, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_text_font(rpm_label, &lv_font_montserrat_28, 0);
    lv_obj_align(rpm_label, LV_ALIGN_CENTER, 0, 0);

    rpm_unit_label = lv_label_create(rpm_gauge_container);
    lv_label_set_text(rpm_unit_label, "x1000 RPM");
    lv_obj_set_style_text_color(rpm_unit_label, color_from_hex(EPAPER_GREEN), 0);
    lv_obj_set_style_text_font(rpm_unit_label, &lv_font_montserrat_18, 0);
    lv_obj_align(rpm_unit_label, LV_ALIGN_CENTER, 0, 30);

    // Create central info panel between gauges
    info_panel = lv_obj_create(gauge_panel);
    lv_obj_set_size(info_panel, 220, 150);
    lv_obj_set_style_bg_color(info_panel, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_width(info_panel, 0, 0);
    lv_obj_align(info_panel, LV_ALIGN_CENTER, 0, 20);

    // Create gear indicator with enhanced styling
    lv_obj_t *gear_container = lv_obj_create(info_panel);
    lv_obj_set_size(gear_container, 80, 50);
    lv_obj_set_style_bg_color(gear_container, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_radius(gear_container, CORNER_RADIUS, 0);
    lv_obj_align(gear_container, LV_ALIGN_TOP_MID, 0, 5);
    
    gear_label = lv_label_create(gear_container);
    lv_label_set_text(gear_label, "N");
    lv_obj_set_style_text_color(gear_label, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_text_font(gear_label, &lv_font_montserrat_28, 0);
    lv_obj_center(gear_label);

    // Create fuel level display with enhanced styling (adjusted position to avoid overlap)
    lv_obj_t *fuel_container = lv_obj_create(info_panel);
    lv_obj_set_size(fuel_container, 90, 40);
    lv_obj_set_style_bg_color(fuel_container, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(fuel_container, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(fuel_container, 2, 0);
    lv_obj_align(fuel_container, LV_ALIGN_BOTTOM_LEFT, 5, -5);
    
    lv_obj_t *fuel_title = lv_label_create(fuel_container);
    lv_label_set_text(fuel_title, "FUEL");
    lv_obj_set_style_text_color(fuel_title, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_text_font(fuel_title, &lv_font_montserrat_12, 0);
    lv_obj_align(fuel_title, LV_ALIGN_TOP_MID, 0, 2);

    fuel_label = lv_label_create(fuel_container);
    lv_label_set_text(fuel_label, "100%");
    lv_obj_set_style_text_color(fuel_label, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_text_font(fuel_label, &lv_font_montserrat_16, 0);
    lv_obj_align(fuel_label, LV_ALIGN_BOTTOM_MID, 0, -2);

    // Create temperature display with enhanced styling (adjusted position to avoid overlap)
    lv_obj_t *temp_container = lv_obj_create(info_panel);
    lv_obj_set_size(temp_container, 90, 40);
    lv_obj_set_style_bg_color(temp_container, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(temp_container, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(temp_container, 2, 0);
    lv_obj_align(temp_container, LV_ALIGN_BOTTOM_RIGHT, -5, -5);
    
    lv_obj_t *temp_title = lv_label_create(temp_container);
    lv_label_set_text(temp_title, "TEMP");
    lv_obj_set_style_text_color(temp_title, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_text_font(temp_title, &lv_font_montserrat_12, 0);
    lv_obj_align(temp_title, LV_ALIGN_TOP_MID, 0, 2);

    temp_label = lv_label_create(temp_container);
    lv_label_set_text(temp_label, "25°C");
    lv_obj_set_style_text_color(temp_label, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_text_font(temp_label, &lv_font_montserrat_16, 0);
    lv_obj_align(temp_label, LV_ALIGN_BOTTOM_MID, 0, -2);

    // Create odometer display with enhanced styling
    lv_obj_t *odo_container = lv_obj_create(main_container);
    lv_obj_set_size(odo_container, 280, 40);
    lv_obj_set_style_bg_color(odo_container, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_radius(odo_container, CORNER_RADIUS, 0);
    lv_obj_align_to(odo_container, gauge_panel, LV_ALIGN_BOTTOM_MID, 0, 5);
    
    lv_obj_t *odo_title = lv_label_create(odo_container);
    lv_label_set_text(odo_title, "ODOMETER:");
    lv_obj_set_style_text_color(odo_title, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_text_font(odo_title, &lv_font_montserrat_16, 0);
    lv_obj_align(odo_title, LV_ALIGN_LEFT_MID, 10, 0);

    odometer_label = lv_label_create(odo_container);
    lv_label_set_text(odometer_label, "000000 km");
    lv_obj_set_style_text_color(odometer_label, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_text_font(odometer_label, &lv_font_montserrat_16, 0);
    lv_obj_align(odometer_label, LV_ALIGN_RIGHT_MID, -10, 0);

    // Create warning indicators panel (redesigned with actual warning lights)
    lv_obj_t *warning_panel_container = lv_obj_create(main_container);
    lv_obj_set_size(warning_panel_container, lv_pct(100), 80); // Increased height for better design
    lv_obj_set_style_bg_color(warning_panel_container, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(warning_panel_container, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(warning_panel_container, BORDER_WIDTH, 0);
    lv_obj_set_style_radius(warning_panel_container, CORNER_RADIUS, 0);
    lv_obj_align_to(warning_panel_container, gauge_panel, LV_ALIGN_OUT_BOTTOM_MID, 0, PANEL_PADDING);

    // Create warning title
    lv_obj_t *warning_title = lv_label_create(warning_panel_container);
    lv_label_set_text(warning_title, "VEHICLE STATUS");
    lv_obj_set_style_text_color(warning_title, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_text_font(warning_title, &lv_font_montserrat_16, 0);
    lv_obj_align(warning_title, LV_ALIGN_TOP_MID, 0, 0);

    // Create warning indicators panel with actual warning lights
    warning_panel = lv_obj_create(warning_panel_container);
    lv_obj_set_size(warning_panel, lv_pct(95), 45);
    lv_obj_set_style_bg_color(warning_panel, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(warning_panel, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(warning_panel, 1, 0);
    lv_obj_set_style_radius(warning_panel, CORNER_RADIUS/2, 0);
    lv_obj_align_to(warning_panel, warning_title, LV_ALIGN_OUT_BOTTOM_MID, 0, 0);

    // Create individual warning indicators
    // Engine warning light
    lv_obj_t *engine_warning = lv_obj_create(warning_panel);
    lv_obj_set_size(engine_warning, 35, 35);
    lv_obj_set_style_bg_color(engine_warning, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(engine_warning, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(engine_warning, 2, 0);
    lv_obj_set_style_radius(engine_warning, 17, 0);
    lv_obj_align(engine_warning, LV_ALIGN_LEFT_MID, 20, 0);
    
    lv_obj_t *engine_label = lv_label_create(engine_warning);
    lv_label_set_text(engine_label, "ENG");
    lv_obj_set_style_text_color(engine_label, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_text_font(engine_label, &lv_font_montserrat_12, 0);
    lv_obj_center(engine_label);

    // Oil pressure warning light
    lv_obj_t *oil_warning = lv_obj_create(warning_panel);
    lv_obj_set_size(oil_warning, 35, 35);
    lv_obj_set_style_bg_color(oil_warning, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(oil_warning, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(oil_warning, 2, 0);
    lv_obj_set_style_radius(oil_warning, 17, 0);
    lv_obj_align(oil_warning, LV_ALIGN_LEFT_MID, 80, 0);
    
    lv_obj_t *oil_label = lv_label_create(oil_warning);
    lv_label_set_text(oil_label, "OIL");
    lv_obj_set_style_text_color(oil_label, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_text_font(oil_label, &lv_font_montserrat_12, 0);
    lv_obj_center(oil_label);

    // Battery warning light
    lv_obj_t *battery_warning = lv_obj_create(warning_panel);
    lv_obj_set_size(battery_warning, 35, 35);
    lv_obj_set_style_bg_color(battery_warning, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(battery_warning, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(battery_warning, 2, 0);
    lv_obj_set_style_radius(battery_warning, 17, 0);
    lv_obj_align(battery_warning, LV_ALIGN_LEFT_MID, 140, 0);
    
    lv_obj_t *battery_label = lv_label_create(battery_warning);
    lv_label_set_text(battery_label, "BAT");
    lv_obj_set_style_text_color(battery_label, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_text_font(battery_label, &lv_font_montserrat_12, 0);
    lv_obj_center(battery_label);

    // Brake warning light
    lv_obj_t *brake_warning = lv_obj_create(warning_panel);
    lv_obj_set_size(brake_warning, 35, 35);
    lv_obj_set_style_bg_color(brake_warning, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(brake_warning, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(brake_warning, 2, 0);
    lv_obj_set_style_radius(brake_warning, 17, 0);
    lv_obj_align(brake_warning, LV_ALIGN_LEFT_MID, 200, 0);
    
    lv_obj_t *brake_label = lv_label_create(brake_warning);
    lv_label_set_text(brake_label, "BRK");
    lv_obj_set_style_text_color(brake_label, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_text_font(brake_label, &lv_font_montserrat_12, 0);
    lv_obj_center(brake_label);

    // Turn signal left
    lv_obj_t *turn_left_warning = lv_obj_create(warning_panel);
    lv_obj_set_size(turn_left_warning, 35, 35);
    lv_obj_set_style_bg_color(turn_left_warning, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(turn_left_warning, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(turn_left_warning, 2, 0);
    lv_obj_set_style_radius(turn_left_warning, 17, 0);
    lv_obj_align(turn_left_warning, LV_ALIGN_LEFT_MID, 260, 0);
    
    lv_obj_t *turn_left_label = lv_label_create(turn_left_warning);
    lv_label_set_text(turn_left_label, "◄");
    lv_obj_set_style_text_color(turn_left_label, color_from_hex(EPAPER_YELLOW), 0);
    lv_obj_set_style_text_font(turn_left_label, &lv_font_montserrat_16, 0);
    lv_obj_center(turn_left_label);

    // Turn signal right
    lv_obj_t *turn_right_warning = lv_obj_create(warning_panel);
    lv_obj_set_size(turn_right_warning, 35, 35);
    lv_obj_set_style_bg_color(turn_right_warning, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(turn_right_warning, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(turn_right_warning, 2, 0);
    lv_obj_set_style_radius(turn_right_warning, 17, 0);
    lv_obj_align(turn_right_warning, LV_ALIGN_LEFT_MID, 320, 0);
    
    lv_obj_t *turn_right_label = lv_label_create(turn_right_warning);
    lv_label_set_text(turn_right_label, "►");
    lv_obj_set_style_text_color(turn_right_label, color_from_hex(EPAPER_YELLOW), 0);
    lv_obj_set_style_text_font(turn_right_label, &lv_font_montserrat_16, 0);
    lv_obj_center(turn_right_label);

    // High beam indicator
    lv_obj_t *highbeam_warning = lv_obj_create(warning_panel);
    lv_obj_set_size(highbeam_warning, 35, 35);
    lv_obj_set_style_bg_color(highbeam_warning, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_border_color(highbeam_warning, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(highbeam_warning, 2, 0);
    lv_obj_set_style_radius(highbeam_warning, 17, 0);
    lv_obj_align(highbeam_warning, LV_ALIGN_LEFT_MID, 380, 0);
    
    lv_obj_t *highbeam_label = lv_label_create(highbeam_warning);
    lv_label_set_text(highbeam_label, "HI");
    lv_obj_set_style_text_color(highbeam_label, color_from_hex(EPAPER_BLUE), 0);
    lv_obj_set_style_text_font(highbeam_label, &lv_font_montserrat_12, 0);
    lv_obj_center(highbeam_label);

    // Seatbelt warning
    lv_obj_t *seatbelt_warning = lv_obj_create(warning_panel);
    lv_obj_set_size(seatbelt_warning, 35, 35);
    lv_obj_set_style_bg_color(seatbelt_warning, color_from_hex(EPAPER_RED), 0);
    lv_obj_set_style_border_color(seatbelt_warning, color_from_hex(EPAPER_BLACK), 0);
    lv_obj_set_style_border_width(seatbelt_warning, 2, 0);
    lv_obj_set_style_radius(seatbelt_warning, 17, 0);
    lv_obj_align(seatbelt_warning, LV_ALIGN_LEFT_MID, 440, 0);
    
    lv_obj_t *seatbelt_label = lv_label_create(seatbelt_warning);
    lv_label_set_text(seatbelt_label, "BELT");
    lv_obj_set_style_text_color(seatbelt_label, color_from_hex(EPAPER_WHITE), 0);
    lv_obj_set_style_text_font(seatbelt_label, &lv_font_montserrat_12, 0);
    lv_obj_center(seatbelt_label);

    // Store references to gauge containers for updates
    speed_gauge = speed_gauge_container;
    rpm_gauge = rpm_gauge_container;
}

// Update speedometer needle position
void update_speed_gauge(int speed)
{
    if (speed < 0)
        speed = 0;
    if (speed > 200)
        speed = 200;

    // Update digital display
    lv_label_set_text_fmt(speed_label, "%d", speed);

    // Calculate needle angle (-135° to +135°)
    float angle = -135.0f + (270.0f * speed / 200.0f);
    float rad = angle * 3.14159f / 180.0f;

    // Update needle position
    lv_obj_t *speed_bg = lv_obj_get_child(speed_gauge, 1);
    lv_obj_t *needle = lv_obj_get_child(
        speed_bg, lv_obj_get_child_cnt(speed_bg) - 2); // Second to last is needle

    static lv_point_precise_t needle_points[2];
    int large_radius = LARGE_GAUGE_SIZE / 2 - 15;
    needle_points[0].x = LARGE_GAUGE_SIZE / 2;
    needle_points[0].y = LARGE_GAUGE_SIZE / 2;
    needle_points[1].x = LARGE_GAUGE_SIZE / 2 + (large_radius - 10) * cos(rad);
    needle_points[1].y = LARGE_GAUGE_SIZE / 2 + (large_radius - 10) * sin(rad);

    lv_line_set_points(needle, needle_points, 2);
}

// Update tachometer needle position
void update_rpm_gauge(int rpm)
{
    if (rpm < 0)
        rpm = 0;
    if (rpm > 8000)
        rpm = 8000;

    // Update digital display
    lv_label_set_text_fmt(rpm_label, "%d", rpm);

    // Calculate needle angle (-135° to +135°)
    float angle = -135.0f + (270.0f * rpm / 8000.0f);
    float rad = angle * 3.14159f / 180.0f;

    // Update needle position
    lv_obj_t *rpm_bg = lv_obj_get_child(rpm_gauge, 1);
    lv_obj_t *needle = lv_obj_get_child(
        rpm_bg, lv_obj_get_child_cnt(rpm_bg) - 2); // Second to last is needle

    static lv_point_precise_t needle_points[2];
    int large_radius = LARGE_GAUGE_SIZE / 2 - 15;
    needle_points[0].x = LARGE_GAUGE_SIZE / 2;
    needle_points[0].y = LARGE_GAUGE_SIZE / 2;
    needle_points[1].x = LARGE_GAUGE_SIZE / 2 + (large_radius - 10) * cos(rad);
    needle_points[1].y = LARGE_GAUGE_SIZE / 2 + (large_radius - 10) * sin(rad);

    lv_line_set_points(needle, needle_points, 2);
}

void update_fuel_level(int percentage) {
    if (percentage < 0) percentage = 0;
    if (percentage > 100) percentage = 100;
    
    // Update fuel indicator in the info panel
    static char buf[32];
    lv_snprintf(buf, sizeof(buf), "%d%%", percentage);
    lv_label_set_text(fuel_label, buf);
    
    // Add warning color when fuel is low
    lv_color_t color = (percentage <= 15) ? color_from_hex(EPAPER_RED) : color_from_hex(EPAPER_BLACK);
    lv_obj_set_style_text_color(fuel_label, color, 0);
}

void update_engine_temp(int temperature) {
    static char buf[32];
    lv_snprintf(buf, sizeof(buf), "%d°C", temperature);
    lv_label_set_text(temp_label, buf);
    
    // Add warning color for high temperature
    lv_color_t color = (temperature >= 100) ? color_from_hex(EPAPER_RED) : color_from_hex(EPAPER_BLACK);
    lv_obj_set_style_text_color(temp_label, color, 0);
}

void update_gear_position(char gear) {
    char gear_str[2] = {gear, '\0'};
    lv_label_set_text(gear_label, gear_str);
}

void update_odometer(long distance) {
    static char buf[32];
    lv_snprintf(buf, sizeof(buf), "%6ld km", distance);
    lv_label_set_text(odometer_label, buf);
}

void set_warning_indicator(uint8_t indicator_id, bool state) {
    // Find the indicator object by ID and update its state
    lv_obj_t *indicator = lv_obj_get_child(warning_panel, indicator_id);
    if (indicator != NULL) {
        lv_obj_set_style_bg_color(indicator, 
            state ? color_from_hex(EPAPER_RED) : color_from_hex(EPAPER_WHITE), 0);
    }
}