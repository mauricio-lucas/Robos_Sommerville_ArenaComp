#ifndef CONFIG_H
#define CONFIG_H
// ============================================================
//  CONFIG — Robô SOBE-RAMPA
//  Todos os pinos e constantes de ajuste ficam AQUI.
//  Mudou a ligação na protoboard? Mude só este arquivo.
//
//  PLACA: NodeMCU v3 (ESP8266) — lógica 3,3 V
//  DRIVER: TB6612FNG (VCC lógico no 3V3 da NodeMCU; VM na bateria)
// ============================================================

// ---------- PONTES H / MOTORES (TB6612FNG) ----------
// Motor A = esquerdo | Motor B = direito
// Nomes Dx = pinos silkscreen da NodeMCU (definidos pelo core ESP8266).
const int PIN_MOTOR_A_IN1 = D5;   // direção A (GPIO14)
const int PIN_MOTOR_A_IN2 = D6;   // direção A (GPIO12)
const int PIN_MOTOR_B_IN1 = D7;   // direção B (GPIO13)
const int PIN_MOTOR_B_IN2 = D0;   // direção B (GPIO16 — só digital, ok p/ direção)
const int PIN_MOTOR_A_PWM = D1;   // velocidade A (GPIO5)
const int PIN_MOTOR_B_PWM = D2;   // velocidade B (GPIO4)

// STBY do TB6612: enable geral do driver.
// GPIO15 (D8) tem pulldown interno → driver fica desabilitado no boot
// (bom!), e permite "kill-switch" por software (LOW = motores soltos).
const int PIN_STBY = D8;

// Velocidades (0 = parado, 255 = máximo).
// O setup() chama analogWriteRange(255) para manter a escala do Uno.
const int VEL_RETA        = 180;  // andando reto na rampa
const int VEL_CORRECAO    = 120;  // roda interna ao fazer curva suave
const int VEL_SUBIDA      = 220;  // rampa inclinada pede mais força

// ---------- SENSOR IR DE LINHA (TCRT5000, saída analógica) ----------
// Único pino analógico da NodeMCU (entrada até 3,3 V — a placa já
// tem divisor de tensão no A0).
const int PIN_IR_LINHA = A0;

// Calibração da linha — medir com teste C da bancada e ajustar:
// faça o Serial imprimir o valor sobre a linha preta e sobre o branco.
const int LINHA_PRETO_ACIMA_DE = 500;   // leitura ADC acima = preto
// Se sua fita reflete ao contrário, inverta a lógica em rampa.ino.

// ---------- START ----------
// GPIO0 (D3): tem pull-up interno e é strap de boot — com o botão
// PRESSIONADO na energização a placa entra em modo flash.
// Solte o botão antes de ligar/dar reset.
const int PIN_BOTAO_START = D3;
const unsigned long DELAY_START_MS = 3000;

// ---------- UTIL ----------
const unsigned long TEMPO_LOOP_MS = 10;

#endif // CONFIG_H
