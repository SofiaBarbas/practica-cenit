// PRACTICA 5 - Mini maquina de estados: detectar un "despegue".
// Que aprendes: la misma idea que usa el firmware real (f_st_espera_ignicion),
// pero simplificada: si la aceleracion supera un umbral durante cierto tiempo,
// pasamos de EN_RAMPA a DESPEGUE.
// Experimento: sacudi la placa hacia arriba con fuerza. Proba cambiar
// UMBRAL_G y TIEMPO_MIN_MS y fijate cuando detecta y cuando no.
#include "comun.h"
#include <Wire.h>
#include <Adafruit_MPU6050.h>

Adafruit_MPU6050 mpu;

constexpr float UMBRAL_G      = 2.0f;   // <- en el firmware real es 2 g
constexpr int   TIEMPO_MIN_MS = 100;    // <- en el firmware real es 200 ms

enum Estado { EN_RAMPA, DESPEGUE };
Estado estado = EN_RAMPA;
uint32_t inicio_pico_ms = 0;

void setup() {
    pirotecnicos_apagados();
    Serial.begin(115200);
    pinMode(PIN_BUZZER, OUTPUT);
    Wire.begin(PIN_SDA, PIN_SCL);
    if (!mpu.begin(MPU_ADDR)) {
        Serial.println("No encuentro el MPU6050.");
        while (true) delay(1000);
    }
    mpu.setAccelerometerRange(MPU6050_RANGE_16_G);
    Serial.println("Estado: EN_RAMPA");
}

void loop() {
    sensors_event_t a, g, t;
    mpu.getEvent(&a, &g, &t);
    const float ax = a.acceleration.x, ay = a.acceleration.y, az = a.acceleration.z;
    const float g_totales = sqrtf(ax*ax + ay*ay + az*az) / 9.81f;  // quieta = 1 g

    Serial.printf(">g_totales:%.2f\n>estado:%d\n", g_totales, estado);

    switch (estado) {
        case EN_RAMPA:
            if (g_totales >= UMBRAL_G) {
                if (inicio_pico_ms == 0) inicio_pico_ms = millis();  // empieza el pico
                if (millis() - inicio_pico_ms >= TIEMPO_MIN_MS) {
                    estado = DESPEGUE;
                    Serial.println("*** DESPEGUE DETECTADO ***");
                }
            } else {
                inicio_pico_ms = 0;  // fue un golpecito, se reinicia
            }
            break;

        case DESPEGUE:
            // Beeps durante 3 segundos y volvemos a la "rampa" para repetir la prueba
            for (int i = 0; i < 6; i++) {
                digitalWrite(PIN_BUZZER, HIGH); delay(250);
                digitalWrite(PIN_BUZZER, LOW);  delay(250);
            }
            estado = EN_RAMPA;
            inicio_pico_ms = 0;
            Serial.println("Estado: EN_RAMPA");
            break;
    }
    delay(10);
}
