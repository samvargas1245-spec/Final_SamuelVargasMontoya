#include "driver/spi_master.h"
#include "driver/gpio.h"

#define PIN_CLK GPIO_NUM_18
#define PIN_MISO GPIO_NUM_19
#define PIN_MOSI GPIO_NUM_23
#define PIN_CS GPIO_NUM_5

spi_device_handle_t mcp4132_spi;
// 3.a
void spi_bus_init(void) {
    
    spi_bus_config_t bus_cfg = {
        .mosi_io_num   = PIN_MOSI,
        .miso_io_num   = PIN_MISO,
        .sclk_io_num   = PIN_CLK,
        .quadwp_io_num = -1,     
        .quadhd_io_num = -1,        
    };
    spi_bus_initialize(SPI2_HOST, &bus_cfg, SPI_DMA_CH_AUTO);

    // 3.b
    spi_device_interface_config_t dev_cfg = {
        .mode           = MCP4132_SPI_MODE,  
        .clock_speed_hz = MCP4132_SPI_FREQ,
        .spics_io_num   = PIN_CS,
        .queue_size     = 1,
        .command_bits   = 0,  
        .address_bits   = 0,
    };
    spi_bus_add_device(SPI2_HOST, &dev_cfg, &mcp4132_spi);
},
    },
      {
        label: "b) mcp4132_write_register(address, value) — Escribir registro",
        type: "code",
        lang: "c",
        layer: "HAL",
        layerColor: "#00d4aa",
        code: 
      }

    


void mcp4132_write_register(uint8_t address, uint16_t value) {
       
    uint8_t cmd_byte  = ((address & 0x0F) << 4)   
                      | (0x00 << 2)                 
                      | ((value >> 8) & 0x03);       

    // Data Byte: D7:D0
    uint8_t data_byte = (uint8_t)(value & 0xFF);    

    uint8_t tx_buf[2] = { cmd_byte, data_byte };
    uint8_t rx_buf[2] = { 0, 0 };                   

    spi_transaction_t t = {
        .length    = 16,         
        .tx_buffer = tx_buf,
        .rx_buffer = rx_buf,
    };
}
    spi_device_transmit(mcp4132_spi, &t);
    
    
      },
      {
        label: "c) mcp4132_read_register(address) — Leer registro con máscara",
        type: "code",
        lang: "c",
        layer: "HAL",
        layerColor: "#00d4aa",
        code: 


uint16_t mcp4132_read_register(uint8_t address) {
   
    uint8_t cmd_byte  = ((address & 0x0F) << 4)   
                      | (0x03 << 2)                 
                      | 0x00;                      

    uint8_t tx_buf[2] = { cmd_byte, 0x00 };  
    uint8_t rx_buf[2] = { 0x00, 0x00 };

    spi_transaction_t t = {
        .length    = 16,
        .tx_buffer = tx_buf,
        .rx_buffer = rx_buf,
    };
    spi_device_transmit(mcp4132_spi, &t);

    // Reconstruir los 16 bits recibidos
    uint16_t raw = ((uint16_t)rx_buf[0] << 8) | rx_buf[1];

    
    uint16_t data = raw & 0x01FF;


    return data;
}`,
      },
void app_main() {}