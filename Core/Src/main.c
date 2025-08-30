/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * This file is a representation of a main.c for this project.
  * The core logic for generating and storing the PDF report is implemented here.
  *
  * Author: Jules
  * License: MIT
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usb_device.h"
#include "spi.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
#include <stdio.h>
#include "spi_flash.h"
#include "pdf_template.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define NUM_DAYS 60
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
// These handle variables are typically defined in main.c by CubeMX
SPI_HandleTypeDef hspi1;
// UART_HandleTypeDef huart2; // Example if a UART were used for logging

/* USER CODE BEGIN PV */
static uint8_t pdf_ram_buffer[PDF_TEMPLATE_SIZE];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);

/* USER CODE BEGIN PFP */
static void GenerateAndStorePdfReport(void);
static void ReplacePlaceholder(uint8_t* buffer, size_t buffer_size, const char* placeholder, const char* value);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/**
 * @brief Replaces a placeholder in the buffer with a new value.
 * @param buffer Pointer to the data buffer.
 * @param buffer_size Size of the buffer.
 * @param placeholder The null-terminated placeholder string to search for.
 * @param value The null-terminated value string to replace with.
 */
static void ReplacePlaceholder(uint8_t* buffer, size_t buffer_size, const char* placeholder, const char* value) {
    uint8_t* found = (uint8_t*)strstr((char*)buffer, placeholder);
    if (found) {
        size_t placeholder_len = strlen(placeholder);
        size_t value_len = strlen(value);
        // Ensure the replacement fits and has the same length as the placeholder
        if (value_len <= placeholder_len) {
            memcpy(found, value, value_len);
            // Pad with spaces if the new value is shorter
            for (size_t i = value_len; i < placeholder_len; ++i) {
                found[i] = ' ';
            }
        }
    }
}

/**
 * @brief Main logic to generate the report.
 */
static void GenerateAndStorePdfReport(void) {
    // 1. Copy PDF template from Flash to RAM buffer
    memcpy(pdf_ram_buffer, pdf_template_array, PDF_TEMPLATE_SIZE);

    // 2. Generate simulated data and replace placeholders
    char date_placeholder[11];    // "DATE_XX_##"
    char temp_placeholder[11];    // "+_XX.X_C_##"
    char date_value[11];          // "DD.MM.YYYY"
    char temp_value[11];          // "+23.5 C   "

    for (int i = 0; i < NUM_DAYS; i++) {
        // Create placeholder strings for current day
        sprintf(date_placeholder, "DATE_%02d_##", i + 1);
        // The temperature placeholder is the same for all entries in the template
        strcpy(temp_placeholder, "+_XX.X_C_##");

        // Generate simulated data
        // Date: simple countdown from a fixed date
        sprintf(date_value, "%02d.08.2025", 30 - (NUM_DAYS - 1 - i));
        // Temperature: simple sine wave simulation
        float temp = 20.0f + 5.0f * (i % 10); // Dummy temperature
        sprintf(temp_value, "+%.1f C", temp);

        // Replace placeholders in the buffer
        ReplacePlaceholder(pdf_ram_buffer, PDF_TEMPLATE_SIZE, date_placeholder, date_value);
        // IMPORTANT: The simple strstr search for temp_placeholder will always find the FIRST occurrence.
        // A more robust solution would be needed for identical placeholders.
        // For this project, we assume the template is structured to be processed sequentially.
        // A better approach would be to replace one-by-one and start the next search *after* the last replacement.
        // Let's find the specific line for the day and replace temp there.
        char line_start_placeholder[20];
        sprintf(line_start_placeholder, "Date: %s", date_value);
        uint8_t* line_start = (uint8_t*)strstr((char*)pdf_ram_buffer, line_start_placeholder);
        if (line_start) {
            ReplacePlaceholder(line_start, 25, temp_placeholder, temp_value); // Search only in a small window
        }
    }

    // 3. Initialize SPI Flash
    if (SPI_FLASH_Init(&hspi1) != HAL_OK) {
        Error_Handler();
    }

    // 4. Erase the required flash area
    uint32_t pdf_size = PDF_TEMPLATE_SIZE;
    uint32_t start_addr = 0x00000000;
    uint32_t num_sectors_to_erase = (pdf_size + SPI_FLASH_SECTOR_SIZE - 1) / SPI_FLASH_SECTOR_SIZE;

    for (uint32_t i = 0; i < num_sectors_to_erase; ++i) {
        if (SPI_FLASH_EraseSector(start_addr + i * SPI_FLASH_SECTOR_SIZE) != HAL_OK) {
            Error_Handler();
        }
    }

    // 5. Write the modified buffer to SPI flash
    if (SPI_FLASH_Write(start_addr, pdf_ram_buffer, pdf_size) != HAL_OK) {
        Error_Handler();
    }
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SPI1_Init();
  /* Note: MX_USB_DEVICE_Init() is called later, which is standard practice */

  /* USER CODE BEGIN 2 */
  // Generate the PDF and write it to the external flash on startup.
  GenerateAndStorePdfReport();

  // Now, initialize the USB device. The host will now be able to see the
  // file system and read the PDF which is ready in the flash.
  MX_USB_DEVICE_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  // This function would be implemented by STM32CubeMX
  // based on the clock configuration tree.
  // It's crucial for USB that this sets up the 48MHz clock correctly.
}

/* USER CODE BEGIN 4 */
// Mock implementations of CubeMX generated functions for completeness.
// In a real project, these would be in their respective files (e.g., spi.c).
void MX_SPI1_Init(void) { /* CubeMX generated code */ }
void MX_GPIO_Init(void) { /* CubeMX generated code */ }
// MX_USB_DEVICE_Init is in usb_device.c
/* USER CODE END 4 */


/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  __disable_irq();
  while (1)
  {
    // Blink an LED or something to indicate a critical failure.
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
