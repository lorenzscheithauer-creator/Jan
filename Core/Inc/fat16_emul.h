/*
 * fat16_emul.h
 *
 *  Created on: Aug 30, 2025
 *      Author: Jules
 *
 *  Defines the structures and constants for emulating a read-only
 *  FAT16 filesystem for the USB Mass Storage Class.
 *
 *  This creates a virtual disk with one file: "REPORT.PDF".
 *
 *  License: MIT
 */

#ifndef INC_FAT16_EMUL_H_
#define INC_FAT16_EMUL_H_

#include <stdint.h>
#include "pdf_template.h" // For PDF_TEMPLATE_SIZE

// --- Disk Geometry and Layout ---

#define FAT_BLOCK_SIZE              512   // Bytes per sector
#define FAT_SECTORS_PER_CLUSTER     8     // 4KB clusters
#define FAT_CLUSTER_SIZE            (FAT_BLOCK_SIZE * FAT_SECTORS_PER_CLUSTER)

// The size of our report file must be the exact size of the template array.
#define FAT_FILE_SIZE_BYTES         (PDF_TEMPLATE_SIZE - 1) // -1 to exclude null terminator from sizeof

// Calculate how many clusters are needed for the file.
#define FAT_FILE_CLUSTERS           ((FAT_FILE_SIZE_BYTES + FAT_CLUSTER_SIZE - 1) / FAT_CLUSTER_SIZE)

// Let's define the disk layout (in sectors)
#define FAT_RESERVED_SECTOR_COUNT   1     // Boot Sector
#define FAT_NUMBER_OF_FATS          2     // Standard for FAT16
#define FAT_ROOT_ENTRY_COUNT        16    // Max root entries (16 * 32 bytes = 512 bytes = 1 sector)
#define FAT_SECTORS_FOR_ROOT_DIR    ((FAT_ROOT_ENTRY_COUNT * 32 + FAT_BLOCK_SIZE - 1) / FAT_BLOCK_SIZE)

// Calculate size of FAT table. 2 bytes per cluster entry.
// We need at least (FAT_FILE_CLUSTERS + 2) entries. Let's allocate a full sector.
#define FAT_SECTORS_PER_FAT         1
#define FAT_TOTAL_SECTORS           (FAT_RESERVED_SECTOR_COUNT + (FAT_NUMBER_OF_FATS * FAT_SECTORS_PER_FAT) + FAT_SECTORS_FOR_ROOT_DIR + (FAT_FILE_CLUSTERS * FAT_SECTORS_PER_CLUSTER))

// --- Logical Block Addresses (LBA) ---
#define LBA_BOOT_SECTOR             0
#define LBA_FAT1_START              FAT_RESERVED_SECTOR_COUNT
#define LBA_FAT2_START              (LBA_FAT1_START + FAT_SECTORS_PER_FAT)
#define LBA_ROOT_DIR_START          (LBA_FAT2_START + FAT_SECTORS_PER_FAT)
#define LBA_DATA_START              (LBA_ROOT_DIR_START + FAT_SECTORS_FOR_ROOT_DIR)

// --- File and Volume Definitions ---
#define FAT_VOLUME_LABEL            "STM32-REPORT" // 11 chars max
#define FAT_FILE_NAME               "REPORT  PDF"  // 8.3 format, padded with spaces

// --- Pre-built Filesystem Data Structures ---

// FAT16 Boot Sector (512 bytes)
const uint8_t fat16_boot_sector[FAT_BLOCK_SIZE] = {
    0xEB, 0x3C, 0x90,                               // Jump instruction
    'M','S','D','O','S','5','.','0',                // OEM Name
    (uint8_t)(FAT_BLOCK_SIZE), (uint8_t)(FAT_BLOCK_SIZE >> 8), // Bytes per sector
    (uint8_t)(FAT_SECTORS_PER_CLUSTER),             // Sectors per cluster
    (uint8_t)(FAT_RESERVED_SECTOR_COUNT), (uint8_t)(FAT_RESERVED_SECTOR_COUNT >> 8), // Reserved sector count
    (uint8_t)(FAT_NUMBER_OF_FATS),                  // Number of FATs
    (uint8_t)(FAT_ROOT_ENTRY_COUNT), (uint8_t)(FAT_ROOT_ENTRY_COUNT >> 8), // Root entry count
    (uint8_t)(FAT_TOTAL_SECTORS), (uint8_t)(FAT_TOTAL_SECTORS >> 8), // Total sectors (16-bit)
    0xF8,                                           // Media type (F8 for fixed disk)
    (uint8_t)(FAT_SECTORS_PER_FAT), (uint8_t)(FAT_SECTORS_PER_FAT >> 8), // Sectors per FAT
    0x3F, 0x00,                                     // Sectors per track
    0xFF, 0x00,                                     // Number of heads
    0x00, 0x00, 0x00, 0x00,                         // Hidden sectors
    (uint8_t)(FAT_TOTAL_SECTORS > 0xFFFF ? FAT_TOTAL_SECTORS : 0), // Total sectors (32-bit)
    (uint8_t)(FAT_TOTAL_SECTORS > 0xFFFF ? FAT_TOTAL_SECTORS >> 8 : 0),
    (uint8_t)(FAT_TOTAL_SECTORS > 0xFFFF ? FAT_TOTAL_SECTORS >> 16 : 0),
    (uint8_t)(FAT_TOTAL_SECTORS > 0xFFFF ? FAT_TOTAL_SECTORS >> 24 : 0),
    0x80,                                           // Drive number
    0x00,                                           // Reserved
    0x29,                                           // Boot signature
    0x12, 0x34, 0x56, 0x78,                         // Volume ID
    'S','T','M','3','2','-','R','E','P','O','R',      // Volume label (11 bytes)
    'F','A','T','1','6',' ',' ',' ',                // Filesystem type (8 bytes)
    // --- Boot code (not used) ---
    [510] = 0x55,                                   // Boot sector signature
    [511] = 0xAA
};

// FAT16 Root Directory (1 sector = 512 bytes)
const uint8_t fat16_root_dir[FAT_BLOCK_SIZE] = {
    // Entry 1: Volume Label
    'S','T','M','3','2','-','R','E','P','O','R',      // Filename (11 bytes)
    0x08,                                           // Attribute: Volume Label
    0x00,                                           // Reserved
    0x00,                                           // Creation time tenth
    0x00, 0x00,                                     // Creation time
    0x00, 0x00,                                     // Creation date
    0x00, 0x00,                                     // Last access date
    0x00, 0x00,                                     // Reserved (high 2 bytes of start cluster)
    0x00, 0x00,                                     // Last modified time
    0x00, 0x00,                                     // Last modified date
    0x00, 0x00,                                     // Start cluster (0 for volume label)
    0x00, 0x00, 0x00, 0x00,                         // File size (0 for volume label)

    // Entry 2: REPORT.PDF (Read-Only)
    'R','E','P','O','R','T',' ',' ','P','D','F',      // Filename 8.3 format
    0x01,                                           // Attribute: Read-Only
    0x00,                                           // Reserved
    0x00, 0x18, 0x5A, 0x94, 0x47, 0x54, 0x47, 0x54, 0x00, 0x00, // Dummy date/time
    0x02, 0x00,                                     // Start cluster (2)
    (uint8_t)(FAT_FILE_SIZE_BYTES),                 // File size
    (uint8_t)(FAT_FILE_SIZE_BYTES >> 8),
    (uint8_t)(FAT_FILE_SIZE_BYTES >> 16),
    (uint8_t)(FAT_FILE_SIZE_BYTES >> 24),
};

// FAT Table (1 sector = 512 bytes)
// We create this dynamically in code if needed, but for a single static file,
// a pre-built one is easier.
// For this example, we will build it on-the-fly in usbd_storage_if.c
// as it depends on the final file size.

#endif /* INC_FAT16_EMUL_H_ */
