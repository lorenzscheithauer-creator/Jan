# Anleitung: STM32CubeMX-Projekt für PDF-Report-Generator

Diese Anleitung beschreibt die notwendigen Schritte, um ein STM32CubeIDE-Projekt für den STM32F401CCU6 mit den erforderlichen Peripherieeinstellungen für SPI und USB zu konfigurieren.

## 1. Projekt erstellen und Chip auswählen

1.  Öffnen Sie STM32CubeMX und starten Sie ein neues Projekt über **File > New Project**.
2.  Wählen Sie den Reiter **MCU/MPU Selector**.
3.  Suchen Sie nach `STM32F401CC` und wählen Sie den `STM32F401CCU6` aus der Liste aus. Klicken Sie auf **Start Project**.
4.  Geben Sie dem Projekt einen Namen (z.B. `STM32_PDF_Report`) und wählen Sie als **Targeted IDE** die `STM32CubeIDE`.

## 2. Pinbelegung und Konfiguration

### a) SPI1 für externen Flash-Speicher

1.  Navigieren Sie zur **Pinout & Configuration** Ansicht.
2.  Klicken Sie auf die Kategorie **Connectivity** auf der linken Seite.
3.  Wählen Sie **SPI1**.
4.  Setzen Sie den **Mode** auf `Full-Duplex Master`.
5.  Die Pins werden automatisch zugewiesen (typischerweise):
    *   `PA5`: `SPI1_SCK` (Serial Clock)
    *   `PA6`: `SPI1_MISO` (Master In Slave Out)
    *   `PA7`: `SPI1_MOSI` (Master Out Slave In)
6.  **Chip Select (CS) Pin konfigurieren:**
    *   Wählen Sie einen freien GPIO-Pin, z.B. `PA4`.
    *   Klicken Sie auf den Pin und setzen Sie seine Funktion auf `GPIO_Output`.
    *   Klicken Sie mit der rechten Maustaste auf den Pin `PA4`, wählen Sie **Enter User Label** und benennen Sie ihn `SPI_CS`, um den Code lesbarer zu machen.

7.  **Parameter-Einstellungen für SPI1:**
    *   Gehen Sie zum Reiter **Parameter Settings** für SPI1.
    *   **Frame Format:** `Motorola`
    *   **Data Size:** `8 Bits`
    *   **First Bit:** `MSB First`
    *   **Clock Polarity (CPOL):** `Low`
    *   **Clock Phase (CPHA):** `1 Edge`
    *   **Prescaler (for Baud Rate):** Wählen Sie einen Prescaler, der eine moderate Geschwindigkeit ergibt (z.B. 16 oder 32). Dies hängt von Ihrem Systemtakt ab. Eine Geschwindigkeit von ca. 1-5 MHz ist für den Anfang sicher.

### b) USB für Mass Storage Class (MSC)

1.  Klicken Sie auf die Kategorie **Connectivity**.
2.  Wählen Sie **USB_OTG_FS**.
3.  Setzen Sie den **Mode** auf `Device_Only`.
4.  Die Pins `PA11` (`USB_DM`) und `PA12` (`USB_DP`) werden automatisch aktiviert.

## 3. Middleware konfigurieren

1.  Klicken Sie auf die Kategorie **Middleware** auf der linken Seite.
2.  Wählen Sie **USB_DEVICE**.
3.  Setzen Sie die **Class for FS IP** auf `Mass Storage Class`.
4.  In den **Parameter Settings** für USB_DEVICE können Sie die USB-Strings anpassen (optional, aber empfohlen):
    *   **PRODUCT_STRING:** `STM32-REPORT`
    *   **MANUFACTURER_STRING:** `STMicroelectronics`
    *   **SERIAL_NUMBER_STRING:** Eine eindeutige Nummer

## 4. Taktkonfiguration (Clock Configuration)

1.  Öffnen Sie den Reiter **Clock Configuration**.
2.  Stellen Sie sicher, dass das System mit einer stabilen Taktquelle läuft (HSE oder HSI).
3.  **Wichtig für USB:** Der Takt für den USB-Block muss exakt **48 MHz** betragen. STM32CubeMX löst dies normalerweise automatisch, wenn Sie den `USB_OTG_FS` aktivieren. Überprüfen Sie den Pfad zur `48MHz clocks mux` und stellen Sie sicher, dass er korrekt konfiguriert ist.

## 5. Projekt generieren

1.  Gehen Sie zum Reiter **Project Manager**.
2.  Überprüfen Sie die Projekteinstellungen.
3.  Klicken Sie oben rechts auf **GENERATE CODE**.
4.  Öffnen Sie das Projekt in STM32CubeIDE, wenn Sie dazu aufgefordert werden.

Nach diesen Schritten ist Ihr Projekt mit der grundlegenden Hardware-Abstraktionsschicht (HAL) für SPI1 und der USB Device Library (MSC) initialisiert. Sie können nun mit der Implementierung der spezifischen Treiber und der Anwendungslogik beginnen.
