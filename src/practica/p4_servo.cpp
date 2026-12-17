// PRACTICA 4 - Mover el servo escribiendo el angulo por el monitor serie.
// Que aprendes: un servo se controla con pulsos (PWM); el ancho del pulso = angulo.
// Uso: abri el monitor serie, escribi un numero entre 0 y 180 y apreta Enter.
// Conectar el servo al conector de abajo (D27 / GND / 3V3).
#include "comun.h"
#include <ESP32Servo.h>

Servo servo;

void setup() {
    pirotecnicos_apagados();
    Serial.begin(115200);
    servo.attach(PIN_SERVO, 500, 2500);  // pulso minimo y maximo en microsegundos
    servo.write(0);
    Serial.println("Escribi un angulo (0-180) y Enter:");
}

void loop() {
    if (Serial.available()) {
        const int angulo = Serial.parseInt();
        while (Serial.available()) Serial.read();  // descarta el Enter
        if (angulo >= 0 && angulo <= 180) {
            servo.write(angulo);
            Serial.printf("Servo a %d grados\n", angulo);
        } else {
            Serial.println("Fuera de rango (0-180)");
        }
    }
}
