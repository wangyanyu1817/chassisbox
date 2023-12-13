/*
 * soft-spi.c
 *
 *  Created on: 2023Äê11ÔÂ15ÈÕ
 *      Author: wangyanyu
 */

#include "sdk_project_config.h"
#include "soft-spi.h"
#include "log.h"

static inline void soft_spi_delay_50ns(uint32_t time)
{
	uint32_t i;
	uint8_t cnt;
	for(i = 0; i < time; i++) {
		cnt = 30;
		while(cnt--);
	}
};

void soft_spi_write(uint8_t data) //period 9.8us
{
	uint8_t temp;
	temp = data & 0xff;
	for(uint8_t i = 0; i < 8; i++) {
		SOFT_SPI_CLK_SET_LOW;
		soft_spi_delay_50ns(1);
		if((temp & 0x80) != 0) {
			SOFT_SPI_MOSI_SET_HIGH;
		} else {
			SOFT_SPI_MOSI_SET_LOW;
		}
		temp <<= 1;
		soft_spi_delay_50ns(1);
		SOFT_SPI_CLK_SET_HIGH;
		soft_spi_delay_50ns(2);
	}
}

uint8_t soft_spi_read() // period 9.3 us
{
	uint8_t temp;
	for(uint8_t i = 0; i < 8; i++) { //
		SOFT_SPI_CLK_SET_LOW;
		soft_spi_delay_50ns(2);
		temp <<= 1;
		temp = (SOFT_SPI_MISO_GET == 1) ? (temp | 0x01) : (temp);
		SOFT_SPI_CLK_SET_HIGH;
		soft_spi_delay_50ns(2);
	}
	return temp;
}

void test_soft_spi()
{
	uint8_t id;
//	for(int i = 0; i < 5; i++) {
//		soft_spi_write(0xff);
//	}
//	soft_spi_delay_50ns(1000);
	soft_spi_write(0x60);
	id = soft_spi_read();
	log_printf("ad7190 read id: 0x%x\r\n", id);
}
