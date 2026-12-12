#include "display.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_ili9341.h"

void display_spi_init(spi_bus_config_t bus_config) {
    ESP_ERROR_CHECK(spi_bus_initialize(LCD_HOST, &bus_config, SPI_DMA_CH_AUTO));
}

void display_init(display_t *display, esp_lcd_panel_io_spi_config_t io_config, esp_lcd_panel_dev_config_t panel_config) {
    display->io_handle = NULL;
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi(LCD_HOST, &io_config, &(display->io_handle)));
    display->panel_handle = NULL;
    ESP_ERROR_CHECK(esp_lcd_new_panel_ili9341(display->io_handle, &panel_config, &(display->panel_handle)));
    ESP_ERROR_CHECK(esp_lcd_panel_reset(display->panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_init(display->panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_mirror(display->panel_handle, true, false));
}