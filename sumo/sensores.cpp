// ============================================================
//  MÓDULO SENSORES — implementação
//  Usa a biblioteca Adafruit_VL53L0X (por isso é .cpp e não .c).
//  O TCA9548A (mux I2C) não precisa de biblioteca: selecionar o
//  canal é escrever 1 byte (bitmask) no endereço do mux.
// ============================================================
#include "sensores.h"
#include "config.h"

#include <Wire.h>
#include <Adafruit_VL53L0X.h>

Adafruit_VL53L0X laser_frente;

// Seleciona o canal do TCA9548A (bitmask 1<<canal)
bool mux_selecionar_canal(uint8_t canal) {
    Wire.beginTransmission(ENDERECO_MUX);
    Wire.write((uint8_t)(1 << canal));
    return Wire.endTransmission() == 0;
}

bool sensores_iniciar(void) {
    pinMode(PIN_BORDA_TRIG, OUTPUT);
    pinMode(PIN_BORDA_ECHO, INPUT);

    Wire.begin();
    if (!mux_selecionar_canal(CANAL_LASER_FRENTE)) return false;

    // Coloca o laser isolado no canal 0 do mux e inicia
    if (!laser_frente.begin(0x29)) return false;
    laser_frente.startRangeContinuous();

    return true;
}

int16_t sensores_ler_oponente_mm(void) {
    // garante que estamos falando com o canal certo
    mux_selecionar_canal(CANAL_LASER_FRENTE);

    VL53L0X_RangingMeasurementData_t medicao;
    laser_frente.rangingTest(&medicao, false);

    if (medicao.RangeStatus != 4) {       // 4 = leitura inválida
        return (int16_t)medicao.RangeMilliMeter;
    }
    return -1;                            // falhou
}

unsigned long sensores_ler_borda_cm(void) {
    // média de 3 leituras para filtrar ruído dos motores
    unsigned long soma = 0;
    for (int i = 0; i < 3; i++) {
        digitalWrite(PIN_BORDA_TRIG, LOW);  delayMicroseconds(2);
        digitalWrite(PIN_BORDA_TRIG, HIGH); delayMicroseconds(10);
        digitalWrite(PIN_BORDA_TRIG, LOW);
        unsigned long dur = pulseIn(PIN_BORDA_ECHO, HIGH, 25000UL);
        soma += dur * 0.0343 / 2.0;       // converte para cm
        delay(5);
    }
    return soma / 3;
}

bool sensores_borda_detectada(void) {
    unsigned long cm = sensores_ler_borda_cm();
    // Fora da faixa = o chão sob o sensor mudou = borda/queda
    return (cm < BORDA_MIN_CM || cm > BORDA_MAX_CM);
}
