/*
 * spi_flash.h
 *
 *  Created on: Aug 30, 2025
 *      Author: Jules
 *
 *  Simple driver for a generic SPI NOR Flash memory (e.g., W25Q128).
 *  License: MIT
 */

#ifndef INC_SPI_FLASH_H_
#define INC_SPI_FLASH_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>

/* Pin and Port for Chip Select (CS) */
// This should match the GPIO pin configured in STM32CubeMX.
#define SPI_CS_PIN  GPIO_PIN_4
#define SPI_CS_PORT GPIOA

/* SPI Flash Commands (example for W25Q128) */
#define W25Q_WRITE_ENABLE       0x06
#define W25Q_WRITE_DISABLE      0x04
#define W25Q_READ_STATUS_REG1   0x05
#define W25Q_PAGE_PROGRAM       0x02
#define W25Q_SECTOR_ERASE_4K    0x20
#define W25Q_READ_DATA          0x03
#define W25Q_JEDEC_ID           0x9F

/* Status Register Bits */
#define W25Q_STATUS_REG1_BUSY_BIT 0x01 // Busy flag

/* Flash Memory Properties */
#define SPI_FLASH_PAGE_SIZE     256    // 256 bytes per page
#define SPI_FLASH_SECTOR_SIZE   4096   // 4 KB per sector

/**
 * @brief Initializes the SPI flash driver.
 * @param hspi Pointer to the SPI_HandleTypeDef structure for the SPI peripheral.
 * @retval HAL_StatusTypeDef
 */
HAL_StatusTypeDef SPI_FLASH_Init(SPI_HandleTypeDef *hspi);

/**
 * @brief Reads the JEDEC ID of the flash chip to verify communication.
 * @param buffer Pointer to a 3-byte array to store the ID (Manufacturer, Device ID).
 * @retval HAL_StatusTypeDef
 */
HAL_StatusTypeDef SPI_FLASH_ReadJedecID(uint8_t *buffer);

/**
 * @brief Erases a single sector (4KB) of the flash memory.
 * @param sector_addr The address within the sector to be erased.
 * @retval HAL_StatusTypeDef
 */
HAL_StatusTypeDef SPI_FLASH_EraseSector(uint32_t sector_addr);

/**
 * @brief Writes data to the flash memory.
 *        Handles page boundaries automatically.
 * @param addr The starting address to write to.
 * @param data Pointer to the data buffer to be written.
 * @param size The number of bytes to write.
 * @retval HAL_StatusTypeDef
 */
HAL_StatusTypeDef SPI_FLASH_Write(uint32_t addr, const uint8_t *data, uint32_t size);

/**
 * @brief Reads data from the flash memory.
 * @param addr The starting address to read from.
 * @param data Pointer to the buffer to store the read data.
 * @param size The number of bytes to read.
 * @retval HAL_StatusTypeDef
 */
HAL_StatusTypeDef SPI_FLASH_Read(uint32_t addr, uint8_t *data, uint32_t size);

#endif /* INC_SPI_FLASH_H_ */
