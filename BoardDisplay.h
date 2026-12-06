#pragma once

#include <Arduino.h>
#include <SD_MMC.h>
#include <LovyanGFX.hpp>
#include "StatusLed.h"

// =========================================================================
// 1. CONFIGURACIÓN DE HARDWARE (Pines internos del LILYGO T-Dongle-S3)
// =========================================================================
class LGFX_TDongleS3 : public lgfx::LGFX_Device {
    lgfx::Panel_ST7735S _panel_instance;
    lgfx::Bus_SPI       _bus_instance;
    lgfx::Light_PWM     _light_instance;

public:
    LGFX_TDongleS3(void) {
        // Bus SPI para comunicación con la pantalla
        {
            auto cfg = _bus_instance.config();
            cfg.spi_host    = SPI3_HOST;
            cfg.spi_mode    = 0;
            cfg.freq_write  = 27000000;
            cfg.freq_read   = 16000000;
            cfg.spi_3wire   = true;
            cfg.use_lock    = true;
            cfg.dma_channel = SPI_DMA_CH_AUTO;
            cfg.pin_sclk    = 5;
            cfg.pin_mosi    = 3;
            cfg.pin_miso    = -1;
            cfg.pin_dc      = 2;
            _bus_instance.config(cfg);
            _panel_instance.setBus(&_bus_instance);
        }

        // Parámetros físicos del panel ST7735 (80x160 px)
        {
            auto cfg = _panel_instance.config();
            cfg.pin_cs           = 4;
            cfg.pin_rst          = 1;
            cfg.pin_busy         = -1;
            cfg.panel_width      = 80;
            cfg.panel_height     = 160;
            cfg.offset_x         = 26;
            cfg.offset_y         = 1;
            cfg.offset_rotation  = 0;
            cfg.dummy_read_pixel = 8;
            cfg.dummy_read_bits  = 1;
            cfg.readable         = false;
            cfg.invert           = true;
            cfg.rgb_order        = false;
            cfg.dlen_16bit       = false;
            cfg.bus_shared       = false;
            _panel_instance.config(cfg);
        }

        // Control de brillo por PWM (GPIO 38, activo en bajo)
        {
            auto cfg = _light_instance.config();
            cfg.pin_bl      = 38;
            cfg.invert      = true;
            cfg.freq        = 44100;
            cfg.pwm_channel = 7;
            _light_instance.config(cfg);
            _panel_instance.setLight(&_light_instance);
        }

        setPanel(&_panel_instance);
    }
};

// =========================================================================
// 2. INTERFAZ DE PANTALLA Y TARJETA TF
// =========================================================================
namespace BoardDisplay {

    // Pines del bus SD_MMC en el T-Dongle-S3
    constexpr int8_t SD_CLK = 12;
    constexpr int8_t SD_CMD = 16;
    constexpr int8_t SD_D0  = 14;
    constexpr int8_t SD_D1  = 17;
    constexpr int8_t SD_D2  = 21;
    constexpr int8_t SD_D3  = 18;

    // Instancia única de la pantalla
    inline LGFX_TDongleS3& screen() {
        static LGFX_TDongleS3 display;
        return display;
    }

    // Dibuja texto en coordenadas exactas (x, y)
    inline void printAt(int32_t x, int32_t y, const String& text,
                        uint16_t color = TFT_WHITE,
                        uint16_t bgColor = TFT_BLACK,
                        uint8_t size = 1) {
        LGFX_TDongleS3& display = screen();
        display.setTextSize(size);
        display.setTextColor(color, bgColor);
        display.setCursor(x, y);
        display.print(text);
    }

    // Borra una franja horizontal en Y y escribe texto nuevo sin parpadeo
    inline void printLine(int32_t y, const String& text,
                          uint16_t color = TFT_WHITE,
                          uint16_t bgColor = TFT_BLACK,
                          uint8_t size = 1) {
        LGFX_TDongleS3& display = screen();
        display.fillRect(4, y, 152, 8 * size, bgColor);
        printAt(8, y, text, color, bgColor, size);
    }

    // Dibuja un indicador compacto [TF] en la esquina superior derecha
    inline void drawTfBadge(bool mounted) {
        LGFX_TDongleS3& display = screen();
        uint16_t badgeColor = mounted ? TFT_GREEN : TFT_RED;
        display.fillRoundRect(134, 6, 20, 13, 2, badgeColor);
        printAt(138, 8, "TF", TFT_BLACK, badgeColor, 1);
    }

    // Limpia la pantalla y redibuja el marco exterior
    inline void clearContent(uint16_t borderColor = TFT_CYAN) {
        LGFX_TDongleS3& display = screen();
        display.fillScreen(TFT_BLACK);
        display.drawRect(0, 0, 160, 80, borderColor);
    }

    // Intenta montar la tarjeta MicroSD usando el bus SD_MMC
    // Intenta montar en modo rápido (4-bit); si falla, reintenta en modo compatible (1-bit)
    inline bool mountTfCard() {
        SD_MMC.setPins(SD_CLK, SD_CMD, SD_D0, SD_D1, SD_D2, SD_D3);
        
        // Intento 1: Modo 4-bit estándar
        if (SD_MMC.begin("/sdcard", false, false, 20000)) {
            if (SD_MMC.cardType() != CARD_NONE) return true;
        }
        
        // Intento 2: Modo 1-bit (soluciona incompatibilidades con ciertas marcas como ADATA)
        SD_MMC.end();
        if (SD_MMC.begin("/sdcard", true, false, 20000)) {
            if (SD_MMC.cardType() != CARD_NONE) return true;
        }
        
        return false;
    }

    // Inicializa hardware, comprueba la tarjeta TF y muestra el resumen
    inline void begin() {
        // Paso 1: Iniciar controlador de pantalla
        StatusLed::setMagenta();
        LGFX_TDongleS3& display = screen();
        display.init();

        // Paso 2: Configurar orientación (horizontal) y brillo
        StatusLed::setOrange();
        display.setRotation(1);
        display.setBrightness(200);
        display.setTextWrap(false);
        clearContent(TFT_CYAN);

        // Paso 3: Verificar tarjeta MicroSD
        const bool cardMounted = mountTfCard();
        drawTfBadge(cardMounted);

        // Paso 4: Mostrar información en pantalla (160x80 horizontal)
        const uint32_t freeHeapKB = ESP.getFreeHeap() / 1024;

        printAt(8, 8, "LILYGO T-Dongle S3", TFT_CYAN);
        printAt(8, 27, String("ESP: ") + ESP.getChipModel(), TFT_WHITE);
        printAt(8, 46, "HEAP: " + String(freeHeapKB) + " KB", TFT_WHITE);

        if (cardMounted) {
            uint64_t cardSizeMB = SD_MMC.cardSize() / (1024 * 1024);
            printAt(8, 65, "TF: OK (" + String(cardSizeMB) + " MB)", TFT_GREEN);
        } else {
            printAt(8, 65, "TF: NO DETECTADA", TFT_RED);
        }

        StatusLed::setYellow();
    }
}
