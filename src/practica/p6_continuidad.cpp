// PRACTICA 6 - Medir la continuidad de los pirotecnicos (SOLO LECTURA).
// Que aprendes: que es una entrada analogica (ADC): el pin mide una tension
// y la convierte en un numero de 0 a 4095.
// Experimento: SIN ignitores, en las borneras PyRO pone un resistor (ej. 10 ohm)
// o un cablecito, y despues sacalo. Mira como cambia la lectura.
// NUNCA conectes un ignitor real para practicar. Este programa no dispara nada.
#include "comun.h"

constexpr int UMBRAL_mV = 900;  // mismo umbral que el firmware real

void setup() {
    pirotecnicos_apagados();
    Serial.begin(115200);
    analogSetAttenuation(ADC_11db);  // rango ~0-3.3 V
}

void loop() {
    const int mv_ppal = analogReadMilliVolts(PIN_CONT_PPAL);
    const int mv_drog = analogReadMilliVolts(PIN_CONT_DROG);

    Serial.printf(">ppal_mV:%d\n>drogue_mV:%d\n", mv_ppal, mv_drog);
    Serial.printf("Principal: %s | Drogue: %s\n",
                  mv_ppal > UMBRAL_mV ? "CONTINUIDAD OK" : "abierto",
                  mv_drog > UMBRAL_mV ? "CONTINUIDAD OK" : "abierto");
    delay(500);
}
