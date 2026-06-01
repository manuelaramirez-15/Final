#include <string.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"

#include "driver/gpio.h"
         
#define PIN_MOSI  19
#define PIN_MISO  23
#define PIN_CLK   18
#define PIN_CS     5

#define FREQ_HZ   1000   
#define SPI_MODE  0 

#define MCP4132_CMD_WRITE  0x00

// Direcciones de registros
#define MCP4132_REG_WIPER0  0x00
#define MCP4132_REG_WIPER1  0x01
#define MCP4132_REG_TCON    0x04

void spi_bus_init (void){
     spi_bus_config_t bus = {
        .mosi_io_num   = PIN_MOSI,
        .miso_io_num   = PIN_MISO,
        .sclk_io_num   = PIN_CLK,
        .quadwp_io_num = -1,       
        .quadhd_io_num = -1,
    };
    esp_err_t ret = spi_bus_initialize(SPI2_HOST, &bus, SPI_DMA_CH_AUTO);
    if (ret != ESP_OK) return ret;

    // ── 2. Agregar el MCP4132 como dispositivo ───────────────────
    spi_device_interface_config_t dev = {
        .mode           = SPI_MODE,  
        .clock_speed_hz = FREQ_HZ,   
        .spics_io_num   = PIN_CS,            
        .queue_size     = 1,
    };
    return spi_bus_add_device(SPI2_HOST, &dev, &spi_bus_init);
}

void mcp4132_write_register (uint8_t addr, uint16_t valor){
    uint8_t byte_alto = (addr << 4)             
                      | (MCP4132_CMD_WRITE) << 2) 
                      | ((valor >> 7) & 0x01);   

    
    uint8_t byte_bajo = valor & 0xFF;           

    uint8_t tx[2] = { byte_alto, byte_bajo };

    uint8_t byte_bajo = valor & 0xFF;            

    uint8_t tx[2] = { byte_alto, byte_bajo };

    // Enviar
    spi_transaction_t t = {
        .length    = 16,        // 16 bits — Fig. 7-1
        .tx_buffer = tx,
        .rx_buffer = NULL,      // Write: no nos importa MISO
    };
    return spi_device_transmit(mcp4132_write_register, &t);
}

void mcp4132_read_register (void) {

}




void app_main(void) {

}

