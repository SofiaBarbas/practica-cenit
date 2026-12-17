// PRACTICA 1 - Hola mundo: hacer sonar el buzzer.
// Que aprendes: que es un pin de salida (HIGH = 3.3 V, LOW = 0 V).
// Para jugar: cambia los tiempos, o arma tu propio patron (ej. SOS en Morse).
#include "comun.h"

void beep(int duracion_ms) {
    digitalWrite(PIN_BUZZER, HIGH);  // prende
    delay(duracion_ms);
    digitalWrite(PIN_BUZZER, LOW);   // apaga
}

void setup() {
    pirotecnicos_apagados();
    Serial.begin(115200);
    pinMode(PIN_BUZZER, OUTPUT);
    Serial.println("Practica 1: buzzer");
}

void loop() {
    beep(100); delay(100);
    beep(100); delay(100);
    beep(400);
    Serial.println("bip bip biiip");
    delay(2000);
}
