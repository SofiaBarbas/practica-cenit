// Pines de la placa CENIT V1 (mismos valores que include/config.h)
#pragma once
#include <Arduino.h>

constexpr int PIN_SDA        = 21;  // Bus I2C (sensores)
constexpr int PIN_SCL        = 22;
constexpr int PIN_BUZZER     = 25;
constexpr int PIN_SERVO      = 27;
constexpr int PIN_PYRO_PPAL  = 13;  // Gate del MOSFET del paracaidas principal
constexpr int PIN_PYRO_DROG  = 12;  // Gate del MOSFET del drogue
constexpr int PIN_CONT_PPAL  = 35;  // Lectura de continuidad (ADC)
constexpr int PIN_CONT_DROG  = 39;  // Lectura de continuidad (ADC, pin "VN")

constexpr uint8_t MPU_ADDR   = 0x69;
constexpr uint8_t BMP_ADDR   = 0x77;

// SEGURIDAD: todos los programas de practica llaman a esto primero.
// Deja los MOSFET de los pirotecnicos apagados pase lo que pase.
inline void pirotecnicos_apagados() {
    pinMode(PIN_PYRO_PPAL, OUTPUT); digitalWrite(PIN_PYRO_PPAL, LOW);
    pinMode(PIN_PYRO_DROG, OUTPUT); digitalWrite(PIN_PYRO_DROG, LOW);
}
