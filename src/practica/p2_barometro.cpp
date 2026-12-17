// PRACTICA 2 - Leer el BMP280 (presion, temperatura y altura).
// Que aprendes: como se lee un sensor por I2C y como la presion se convierte en altura.
// Experimento: deja la placa en la mesa, anota la altura, y subila 1-2 metros
// (o subi un piso por escalera). Mira cuanto cambia y cuanto "ruido" tiene la lectura.
#include "comun.h"
#include <Wire.h>
#include <Adafruit_BMP280.h>

Adafruit_BMP280 bmp;
float altura_inicial = 0;

void setup() {
    pirotecnicos_apagados();
    Serial.begin(115200);
    Wire.begin(PIN_SDA, PIN_SCL);
    if (!bmp.begin(BMP_ADDR)) {
        Serial.println("No encuentro el BMP280. Revisar conexion / direccion I2C.");
        while (true) delay(1000);
    }
    delay(500);
    altura_inicial = bmp.readAltitude(1013.25);  // tomamos la mesa como "cero"
}

void loop() {
    const float presion = bmp.readPressure() / 100.0f;  // Pa -> hPa
    const float temp    = bmp.readTemperature();
    const float altura  = bmp.readAltitude(1013.25) - altura_inicial;

    // Formato ">nombre:valor" -> se grafica solo con la extension Teleplot de VS Code
    Serial.printf(">presion_hPa:%.2f\n>temp_C:%.2f\n>altura_relativa_m:%.2f\n",
                  presion, temp, altura);
    delay(100);
}
