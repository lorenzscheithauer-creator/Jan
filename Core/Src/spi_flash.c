/*
 * spi_flash.c
 *
 *  Created on: Aug 30, 2025
 *      Author: Jules
 *
 *  Simple driver for a generic SPI NOR Flash memory (e.g., W25Q128).
 *  License: MIT
 */

#include "spi_flash.h"

// Static pointer to the SPI handle
static SPI_HandleTypeDef* spi_flash_hspi;

// --- Private Helper Functions ---

static void _SPI_FLASH_CS_Select() {
    HAL_GPIO_WritePin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_RESET);
}

static void _SPI_FLASH_CS_Deselect() {
    HAL_GPIO_WritePin(SPI_CS_PORT, SPI_CS_PIN, GPIO_PIN_SET);
}

static HAL_StatusTypeDef _SPI_FLASH_WriteEnable() {
    uint8_t cmd = W25Q_WRITE_ENABLE;
    _SPI_FLASH_CS_Select();
    HAL_StatusTypeDef status = HAL_SPI_Transmit(spi_flash_hspi, &cmd, 1, HAL_MAX_DELAY);
    _SPI_FLASH_CS_Deselect();
    return status;
}

static HAL_StatusTypeDef _SPI_FLASH_WaitBusy() {
    uint8_t cmd = W25Q_READ_STATUS_REG1;
    uint8_t status_reg;
    HAL_StatusTypeDef status;

    _SPI_FLASH_CS_Select();
    status = HAL_SPI_Transmit(spi_flash_hspi, &cmd, 1, HAL_MAX_DELAY);
    if (status != HAL_OK) {
        _SPI_FLASH_CS_Deselect();
        return status;
    }

    do {
        status = HAL_SPI_Receive(spi_flash_hspi, &status_reg, 1, HAL_MAX_DELAY);
        if (status != HAL_OK) {
            _SPI_FLASH_CS_Deselect();
            return status;
        }
    } while (status_reg & W25Q_STATUS_REG1_BUSY_BIT);

    _SPI_FLASH_CS_Deselect();
    return HAL_OK;
}

// --- Public API Functions ---

HAL_StatusTypeDef SPI_FLASH_Init(SPI_HandleTypeDef *hspi) {
    if (hspi == NULL) {
        return HAL_ERROR;
    }
    spi_flash_hspi = hspi;
    // Deselect chip to ensure it's in a known state
    _SPI_FLASH_CS_Deselect();
    HAL_Delay(10); // Short delay after power-up
    return HAL_OK;
}

HAL_StatusTypeDef SPI_FLASH_ReadJedecID(uint8_t *buffer) {
    uint8_t cmd = W25Q_JEDEC_ID;
    _SPI_FLASH_CS_Select();
    HAL_StatusTypeDef status = HAL_SPI_Transmit(spi_flash_hspi, &cmd, 1, HAL_MAX_DELAY);
    if (status == HAL_OK) {
        status = HAL_SPI_Receive(spi_flash_hspi, buffer, 3, HAL_MAX_DELAY);
    }
    _SPI_FLASH_CS_Deselect();
    return status;
}

HAL_StatusTypeDef SPI_FLASH_EraseSector(uint32_t sector_addr) {
    if (_SPI_FLASH_WriteEnable() != HAL_OK) return HAL_ERROR;

    uint8_t cmd[4];
    cmd[0] = W25Q_SECTOR_ERASE_4K;
    cmd[1] = (sector_addr >> 16) & 0xFF; // Address A23-A16
    cmd[2] = (sector_addr >> 8) & 0xFF;  // Address A15-A8
    cmd[3] = sector_addr & 0xFF;         // Address A7-A0

    _SPI_FLASH_CS_Select();
    HAL_StatusTypeDef status = HAL_SPI_Transmit(spi_flash_hspi, cmd, 4, HAL_MAX_DELAY);
    _SPI_FLASH_CS_Deselect();

    if (status != HAL_OK) return status;

    return _SPI_FLASH_WaitBusy();
}

HAL_StatusTypeDef SPI_FLASH_Write(uint32_t addr, const uint8_t *data, uint32_t size) {
    uint32_t current_addr = addr;
    const uint8_t *current_data = data;
    uint32_t bytes_to_write;

    while (size > 0) {
        if (_SPI_FLASH_WriteEnable() != HAL_OK) return HAL_ERROR;

        uint32_t offset_in_page = current_addr % SPI_FLASH_PAGE_SIZE;
        uint32_t remaining_in_page = SPI_FLASH_PAGE_SIZE - offset_in_page;
        bytes_to_write = (size < remaining_in_page) ? size : remaining_in_page;

        uint8_t cmd[4];
        cmd[0] = W25Q_PAGE_PROGRAM;
        cmd[1] = (current_addr >> 16) & 0xFF;
        cmd[2] = (current_addr >> 8) & 0xFF;
        cmd[3] = current_addr & 0xFF;

        _SPI_FLASH_CS_Select();
        HAL_StatusTypeDef status = HAL_SPI_Transmit(spi_flash_hspi, cmd, 4, HAL_MAX_DELAY);
        if (status != HAL_OK) {
            _SPI_FLASH_CS_Deselect();
            return status;
        }

        status = HAL_SPI_Transmit(spi_flash_hspi, (uint8_t*)current_data, bytes_to_write, HAL_MAX_DELAY);
        _SPI_FLASH_CS_Deselect();

        if (status != HAL_OK) return status;

        if (_SPI_FLASH_WaitBusy() != HAL_OK) return HAL_ERROR;

        current_addr += bytes_to_write;
        current_data += bytes_to_write;
        size -= bytes_to_write;
    }

    return HAL_OK;
}

HAL_StatusTypeDef SPI_FLASH_Read(uint32_t addr, uint8_t *data, uint32_t size) {
    uint8_t cmd[4];
    cmd[0] = W25Q_READ_DATA;
    cmd[1] = (addr >> 16) & 0xFF;
    cmd[2] = (addr >> 8) & 0xFF;
    cmd[3] = addr & 0xFF;

    _SPI_FLASH_CS_Select();
    HAL_StatusTypeDef status = HAL_SPI_Transmit(spi_flash_hspi, cmd, 4, HAL_MAX_DELAY);
    if (status != HAL_OK) {
        _SPI_FLASH_CS_Deselect();
        return status;
    }

    status = HAL_SPI_Receive(spi_flash_hspi, data, size, HAL_MAX_DELAY);
    _SPI_FLASH_CS_Deselect();

    return status;
}
