
/*
 * Proyecto: T-Dongle S3 - HID Maintenance Tool
 * Version: 0.3.0
 *
 * Hardware:
 *   LILYGO T-Dongle S3
 *   ESP32-S3
 *
 * Framework:
 *   Arduino ESP32 Core 3.3.12
 *
 * Librerias para instalar desde Library Manager:
 *   LovyanGFX by lovyan03
 *
 * Funcionalidad:
 *   Windows + R
 *   cmd
 *   Ctrl + Shift + Enter
 *   Esperar autorización UAC
 *   Ejecutar powershell en segundo plano
 *
 * USB HID nativo de Espressif.
 */

#include "Ducky.h"
#include "StatusLed.h"
#include "BoardDisplay.h"

// =====================================================
// INICIALIZACIÓN
// =====================================================

void setup() {
  StatusLed::begin();
  Ducky::keyboardInit();
  BoardDisplay::begin();
  Ducky::execute();
}

// =====================================================
// BUCLE PRINCIPAL
// =====================================================

void loop() {
  // Sin acciones repetitivas.
}
