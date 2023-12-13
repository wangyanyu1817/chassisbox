/*
 * soft-spi.h
 *
 *  Created on: 2023Äê11ÔÂ15ÈÕ
 *      Author: wangyanyu
 */

#ifndef AD7190_GENERIC_SOFT_SPI_H_
#define AD7190_GENERIC_SOFT_SPI_H_

#define SOFT_SPI_CLK_SET_LOW (PINS_DRV_ClearPins(PTE, (1 << 0)))
#define SOFT_SPI_CLK_SET_HIGH (PINS_DRV_SetPins(PTE, (1 << 0)))

#define SOFT_SPI_MISO_GET (PINS_DRV_ReadPins(PTE) & (1 << 1))

#define SOFT_SPI_MOSI_SET_LOW (PINS_DRV_ClearPins(PTE, (1 << 2)))
#define SOFT_SPI_MOSI_SET_HIGH (PINS_DRV_SetPins(PTE, (1 << 2)))

#define SOFT_SPI_TEST_INTERVAL (500)

static inline void soft_spi_delay_50ns(__IO uint32_t time);
void soft_spi_write(uint8_t data);
uint8_t soft_spi_read();

void test_soft_spi();

#endif /* AD7190_GENERIC_SOFT_SPI_H_ */
