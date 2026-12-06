#pragma once

#include <SPI.h>
#include <stdint.h>

// Controla el LED APA102 integrado de la T-Dongle S3.
// begin() lo inicializa en blanco; usa amarillo tras iniciar la pantalla,
// azul durante la secuencia y verde al terminar.
// Ajusta los pines o el brillo aquí si cambia la configuración de la placa.
namespace StatusLed {

    // Pines de datos y reloj del LED APA102 en la T-Dongle S3.
    constexpr uint8_t DATA_PIN = 40;
    constexpr uint8_t CLOCK_PIN = 39;

    // Brillo APA102: valor entre 0 (mínimo) y 31 (máximo).
    constexpr uint8_t BRIGHTNESS = 2;

    // Usa un bus SPI distinto al de TFT_eSPI.
    inline SPIClass& ledSPI() {
        static SPIClass bus(HSPI);
        return bus;
    }

    // Escribe un cuadro de color en el LED APA102 integrado.
    inline void setColor(uint8_t red, uint8_t green, uint8_t blue) {
        SPIClass& bus = ledSPI();
        bus.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));

        bus.transfer(0x00);
        bus.transfer(0x00);
        bus.transfer(0x00);
        bus.transfer(0x00);

        bus.transfer(0xE0 | BRIGHTNESS);
        bus.transfer(blue);
        bus.transfer(green);
        bus.transfer(red);

        bus.transfer(0xFF);
        bus.transfer(0xFF);
        bus.transfer(0xFF);
        bus.transfer(0xFF);

        bus.endTransaction();
    }

    // Apaga el LED por completo.
    inline void setOff() {
        setColor(0, 0, 0);
    }

    // Indica un error o detención de emergencia en la secuencia HID.
    inline void setRed() {
        setColor(255, 0, 0);
    }

    // Indica estado inactivo, esperando conexión o modo neutral.
    inline void setWhite() {
        setColor(255, 255, 255);
    }

    // Útil para modos secundarios o depuración (mezcla de verde y azul).
    inline void setCyan() {
        setColor(0, 255, 255);
    }

    // Útil para alertas especiales o configuración (mezcla de rojo y azul).
    inline void setMagenta() {
        setColor(255, 0, 255);
    }

    // Indica que la secuencia HID está comenzando.
    inline void setBlue() {
        setColor(0, 0, 255);
    }

    // Indica que la secuencia HID terminó de enviar sus acciones.
    inline void setGreen() {
        setColor(0, 255, 0);
    }

    inline void setYellow() {
        setColor(255, 160, 0);
    }

    inline void setOrange() {
        setColor(255, 128, 0);
    }

    inline void setPurple() {
        setColor(128, 0, 255);
    }

    inline void setPink() {
        setColor(255, 64, 128);
    }

    // Inicializa el bus del LED y muestra blanco durante la prueba de pantalla.
    inline void begin() {
        ledSPI().begin(CLOCK_PIN, -1, DATA_PIN, -1);
        StatusLed::setWhite();
    }
}