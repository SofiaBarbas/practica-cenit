// PRACTICA 3 - Leer el MPU6050 y calcular la inclinacion.
// Que aprendes: el acelerometro quieto mide la gravedad (9.8 m/s2) y,
// segun en que eje aparece, sabes hacia donde apunta la placa.
// Experimento: con la placa parada (antena arriba) deberia dar ~0 grados.
// Inclinala: si pasa de 30 grados suena el buzzer (como el aborto del firmware real).
// OJO: verifica que eje apunta "hacia arriba" en tu placa. Si con la antena arriba
// no da ~0 grados, cambia EJE_VERTICAL.
#include "comun.h"
#include <Wire.h>
#include <Adafruit_MPU6050.h>

Adafruit_MPU6050 mpu;
enum Eje { X, Y, Z };
constexpr Eje EJE_VERTICAL = Y;          // <- probar X, Y o Z
constexpr float ANGULO_ALARMA = 30.0f;   // <- cambialo y proba

void setup() {
    pirotecnicos_apagados();
    Serial.begin(115200);
    pinMode(PIN_BUZZER, OUTPUT);
    Wire.begin(PIN_SDA, PIN_SCL);
    if (!mpu.begin(MPU_ADDR)) {
        Serial.println("No encuentro el MPU6050. Revisar conexion / direccion I2C.");
        while (true) delay(1000);
    }
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
}

void loop() {
    sensors_event_t a, g, t;
    mpu.getEvent(&a, &g, &t);

    const float ax = a.acceleration.x, ay = a.acceleration.y, az = a.acceleration.z;
    const float modulo = sqrtf(ax*ax + ay*ay + az*az);
    const float vertical = (EJE_VERTICAL == X) ? ax : (EJE_VERTICAL == Y) ? ay : az;

    // Angulo entre el eje vertical de la placa y la gravedad
    float c = vertical / modulo;
    c = constrain(c, -1.0f, 1.0f);
    const float inclinacion = acosf(c) * RAD_TO_DEG;

    digitalWrite(PIN_BUZZER, inclinacion > ANGULO_ALARMA ? HIGH : LOW);

    Serial.printf(">ax:%.2f\n>ay:%.2f\n>az:%.2f\n>inclinacion_deg:%.1f\n",
                  ax, ay, az, inclinacion);
    delay(50);
}
