# ESP32 Ducky

Proyecto para la placa **LILYGO T-Dongle S3 (ESP32-S3)**.

## Dependencias

- Arduino ESP32 Core **3.3.12**
- Librería **LovyanGFX** (instalable desde el Library Manager de Arduino)

## Qué hace

Al encender la placa, inicializa el LED, el teclado USB y la pantalla. Después, la placa se presenta como un teclado y ejecuta esta secuencia en Windows:

1. Abre la ventana Ejecutar con **Windows + R**.
2. Escribe `cmd` y pulsa **Ctrl + Shift + Enter** para solicitar permisos de administrador.
3. Envía **Flecha izquierda** y **Enter** en el aviso de UAC.
4. Inicia PowerShell en una ventana oculta y muestra un mensaje indicando que el proceso terminó.

> La secuencia se ejecuta automáticamente al iniciar. El aviso de UAC requiere la autorización correspondiente; úsalo solo en equipos propios o con permiso.
