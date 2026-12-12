#include "esp_lcd_io_spi.h"
#include "esp_lcd_panel_dev.h"

#define PIN_NUM_SPI_SCLK            18
#define PIN_NUM_SPI_MOSI            19
#define PIN_NUM_SPI_MISO            21
#define LCD_H_RES                   240
#define LCD_V_RES                   320
#define PIN_NUM_LCD_DC              5
#define PIN_NUM_LCD_CS              4
#define PIN_NUM_LCD_RST             0
#define LCD_CMD_BITS                8
#define LCD_PARAM_BITS              8
#define LCD_PIXEL_CLOCK_HZ          (20 * 1000 * 1000)
#define LCD_BACKLIGHT_ON_VALUE      0
#define LCD_BACKLIGHT_OFF_VALUE     1
#define LCD_HOST                    SPI2_HOST

#define DISPLAY_SPI_CONFIG_DEFAULT() (spi_bus_config_t){                      \
    .mosi_io_num = PIN_NUM_SPI_MOSI,                                          \
    .miso_io_num = PIN_NUM_SPI_MISO,                                          \
    .quadwp_io_num = -1,                                                      \
    .quadhd_io_num = -1,                                                      \
    .sclk_io_num = PIN_NUM_SPI_SCLK,                                          \
    .max_transfer_sz = LCD_H_RES * 80 * sizeof(uint16_t),                     \
}

#define DISPLAY_IO_CONFIG_DEFAULT() (esp_lcd_panel_io_spi_config_t) {         \
    .dc_gpio_num = PIN_NUM_LCD_DC,                                            \
    .cs_gpio_num = PIN_NUM_LCD_CS,                                            \
    .pclk_hz = LCD_PIXEL_CLOCK_HZ,                                            \
    .lcd_cmd_bits = LCD_CMD_BITS,                                             \
    .lcd_param_bits = LCD_PARAM_BITS,                                         \
    .spi_mode = 0,                                                            \
    .trans_queue_depth = 10                                                   \
}

#define DISPLAY_PANEL_CONFIG_DEFAULT() (esp_lcd_panel_dev_config_t) {         \
    .reset_gpio_num = PIN_NUM_LCD_RST,                                        \
    .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,                               \
    .bits_per_pixel = 16                                                      \
}

typedef struct display_t {
    esp_lcd_panel_io_handle_t io_handle;
    esp_lcd_panel_handle_t panel_handle;
} display_t;

void display_spi_init(spi_bus_config_t bus_config);
void display_init(display_t *display, esp_lcd_panel_io_spi_config_t io_config, esp_lcd_panel_dev_config_t panel_config);