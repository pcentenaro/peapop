#include "driver/spi_common.h"
#include "esp_lcd_io_spi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_lcd_panel_ops.h"
#include "display.h"

#define PIN_NUM_SPI_SCLK            18
#define PIN_NUM_SPI_MOSI            19
#define PIN_NUM_SPI_MISO            21
#define LCD_H_RES                   240
#define LCD_V_RES                   320

void app_main(void)
{
    spi_bus_config_t bus_config = DISPLAY_SPI_CONFIG_DEFAULT();
    display_spi_init(bus_config);
    display_t display;
    esp_lcd_panel_io_spi_config_t io_config = DISPLAY_IO_CONFIG_DEFAULT();
    esp_lcd_panel_dev_config_t panel_config = DISPLAY_PANEL_CONFIG_DEFAULT();
    display_init(&display, io_config, panel_config);

    uint16_t *color_data = heap_caps_malloc(160 * 50 * sizeof(uint16_t), MALLOC_CAP_DMA);
    for (int i = 0; i < 3000; i++)
    {
        color_data[i] = 0xF800;
    }
    for (int i = 3000; i < 6000; i++)
    {
        color_data[i] = 0x07E0;
    }
    for (int i = 6000; i < 9000; i++)
    {
        color_data[i] = 0x001F;
    }
    esp_lcd_panel_disp_on_off(display.panel_handle, true);
    esp_lcd_panel_draw_bitmap(display.panel_handle, 0, 100, 150, 160, color_data);
}