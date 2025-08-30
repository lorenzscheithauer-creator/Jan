/*
 * pdf_template.h
 *
 *  Created on: Aug 30, 2025
 *      Author: Jules
 *
 *  Contains a template for a PDF file as a C byte array.
 *  This template includes placeholders for dynamic data insertion.
 *  The placeholders have a fixed length to maintain PDF structure integrity.
 *
 *  Placeholders:
 *  - Date:       DATE_XX_## (10 bytes, e.g., "DD.MM.YYYY")
 *  - Temperature: +_XX.X_C_## (10 bytes, e.g., "+25.3 C   ")
 *
 *  License: MIT
 */

#ifndef INC_PDF_TEMPLATE_H_
#define INC_PDF_TEMPLATE_H_

#include <stdint.h>

// This is a *simulation* of a PDF file converted to a C array.
// It is NOT a valid PDF, but demonstrates the placeholder principle.
const unsigned char pdf_template_array[] =
    "%PDF-1.1\n"
    "1 0 obj\n"
    "<< /Type /Catalog /Pages 2 0 R >>\n"
    "endobj\n"
z    "2 0 obj\n"
    "<< /Type /Pages /Kids [3 0 R] /Count 1 >>\n"
    "endobj\n"
    "3 0 obj\n"
    "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 595 842] /Contents 4 0 R >>\n"
    "endobj\n"
    "4 0 obj\n"
    "<< /Length 512 >>\n" // Length is just an example value
    "stream\n"
    "BT\n"
    "/F1 12 Tf\n"
    "100 800 Td (Daily Sensor Report) Tj\n"
    "100 750 Td (Date: DATE_01_## Temp: +_XX.X_C_##) Tj\n"
    "100 735 Td (Date: DATE_02_## Temp: +_XX.X_C_##) Tj\n"
    "100 720 Td (Date: DATE_03_## Temp: +_XX.X_C_##) Tj\n"
    "100 705 Td (Date: DATE_04_## Temp: +_XX.X_C_##) Tj\n"
    "100 690 Td (Date: DATE_05_## Temp: +_XX.X_C_##) Tj\n"
    "100 675 Td (Date: DATE_06_## Temp: +_XX.X_C_##) Tj\n"
    "100 660 Td (Date: DATE_07_## Temp: +_XX.X_C_##) Tj\n"
    "100 645 Td (Date: DATE_08_## Temp: +_XX.X_C_##) Tj\n"
    "100 630 Td (Date: DATE_09_## Temp: +_XX.X_C_##) Tj\n"
    "100 615 Td (Date: DATE_10_## Temp: +_XX.X_C_##) Tj\n"
    "100 600 Td (Date: DATE_11_## Temp: +_XX.X_C_##) Tj\n"
    "100 585 Td (Date: DATE_12_## Temp: +_XX.X_C_##) Tj\n"
    "100 570 Td (Date: DATE_13_## Temp: +_XX.X_C_##) Tj\n"
    "100 555 Td (Date: DATE_14_## Temp: +_XX.X_C_##) Tj\n"
    "100 540 Td (Date: DATE_15_## Temp: +_XX.X_C_##) Tj\n"
    "100 525 Td (Date: DATE_16_## Temp: +_XX.X_C_##) Tj\n"
    "100 510 Td (Date: DATE_17_## Temp: +_XX.X_C_##) Tj\n"
    "100 495 Td (Date: DATE_18_## Temp: +_XX.X_C_##) Tj\n"
    "100 480 Td (Date: DATE_19_## Temp: +_XX.X_C_##) Tj\n"
    "100 465 Td (Date: DATE_20_## Temp: +_XX.X_C_##) Tj\n"
    "100 450 Td (Date: DATE_21_## Temp: +_XX.X_C_##) Tj\n"
    "100 435 Td (Date: DATE_22_## Temp: +_XX.X_C_##) Tj\n"
    "100 420 Td (Date: DATE_23_## Temp: +_XX.X_C_##) Tj\n"
    "100 405 Td (Date: DATE_24_## Temp: +_XX.X_C_##) Tj\n"
    "100 390 Td (Date: DATE_25_## Temp: +_XX.X_C_##) Tj\n"
    "100 375 Td (Date: DATE_26_## Temp: +_XX.X_C_##) Tj\n"
    "100 360 Td (Date: DATE_27_## Temp: +_XX.X_C_##) Tj\n"
    "100 345 Td (Date: DATE_28_## Temp: +_XX.X_C_##) Tj\n"
    "100 330 Td (Date: DATE_29_## Temp: +_XX.X_C_##) Tj\n"
    "100 315 Td (Date: DATE_30_## Temp: +_XX.X_C_##) Tj\n"
    "280 750 Td (Date: DATE_31_## Temp: +_XX.X_C_##) Tj\n"
    "280 735 Td (Date: DATE_32_## Temp: +_XX.X_C_##) Tj\n"
    "280 720 Td (Date: DATE_33_## Temp: +_XX.X_C_##) Tj\n"
    "280 705 Td (Date: DATE_34_## Temp: +_XX.X_C_##) Tj\n"
    "280 690 Td (Date: DATE_35_## Temp: +_XX.X_C_##) Tj\n"
    "280 675 Td (Date: DATE_36_## Temp: +_XX.X_C_##) Tj\n"
    "280 660 Td (Date: DATE_37_## Temp: +_XX.X_C_##) Tj\n"
    "280 645 Td (Date: DATE_38_## Temp: +_XX.X_C_##) Tj\n"
    "280 630 Td (Date: DATE_39_## Temp: +_XX.X_C_##) Tj\n"
    "280 615 Td (Date: DATE_40_## Temp: +_XX.X_C_##) Tj\n"
    "280 600 Td (Date: DATE_41_## Temp: +_XX.X_C_##) Tj\n"
    "280 585 Td (Date: DATE_42_## Temp: +_XX.X_C_##) Tj\n"
    "280 570 Td (Date: DATE_43_## Temp: +_XX.X_C_##) Tj\n"
    "280 555 Td (Date: DATE_44_## Temp: +_XX.X_C_##) Tj\n"
    "280 540 Td (Date: DATE_45_## Temp: +_XX.X_C_##) Tj\n"
    "280 525 Td (Date: DATE_46_## Temp: +_XX.X_C_##) Tj\n"
    "280 510 Td (Date: DATE_47_## Temp: +_XX.X_C_##) Tj\n"
    "280 495 Td (Date: DATE_48_## Temp: +_XX.X_C_##) Tj\n"
    "280 480 Td (Date: DATE_49_## Temp: +_XX.X_C_##) Tj\n"
    "280 465 Td (Date: DATE_50_## Temp: +_XX.X_C_##) Tj\n"
    "280 450 Td (Date: DATE_51_## Temp: +_XX.X_C_##) Tj\n"
    "280 435 Td (Date: DATE_52_## Temp: +_XX.X_C_##) Tj\n"
    "280 420 Td (Date: DATE_53_## Temp: +_XX.X_C_##) Tj\n"
    "280 405 Td (Date: DATE_54_## Temp: +_XX.X_C_##) Tj\n"
    "280 390 Td (Date: DATE_55_## Temp: +_XX.X_C_##) Tj\n"
    "280 375 Td (Date: DATE_56_## Temp: +_XX.X_C_##) Tj\n"
    "280 360 Td (Date: DATE_57_## Temp: +_XX.X_C_##) Tj\n"
    "280 345 Td (Date: DATE_58_## Temp: +_XX.X_C_##) Tj\n"
    "280 330 Td (Date: DATE_59_## Temp: +_XX.X_C_##) Tj\n"
    "280 315 Td (Date: DATE_60_## Temp: +_XX.X_C_##) Tj\n"
    "ET\n"
    "endstream\n"
    "endobj\n"
    "trailer\n"
    "<< /Size 4 /Root 1 0 R >>\n"
    "startxref\n"
    "1234\n" // Dummy xref offset
    "%%EOF\n";

// Define the size of the template array for external use
#define PDF_TEMPLATE_SIZE sizeof(pdf_template_array)

#endif /* INC_PDF_TEMPLATE_H_ */
