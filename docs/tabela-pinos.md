# Tabela de Pinos — Fonte da Verdade

> **Regra:** o que está aqui deve bater com o `config.h` de cada robô.
> Mudou na protoboard? Atualize aqui **e** no `config.h` na mesma hora.

## Comum aos dois robôs (motores via TB6612FNG)

| Sinal TB6612 | Pino Uno (sumô) | Pino NodeMCU v3 (rampa) | Função |
|---|---|---|---|
| AIN1 | D5 | D5 (GPIO14) | Motor esquerdo — direção |
| AIN2 | D6 | D6 (GPIO12) | Motor esquerdo — direção |
| PWMA | D3 (PWM ~) | D1 (GPIO5) | Motor esquerdo — velocidade |
| BIN1 | D9 | D7 (GPIO13) | Motor direito — direção |
| BIN2 | D10 | D0 (GPIO16) | Motor direito — direção |
| PWMB | D11 (PWM ~) | D2 (GPIO4) | Motor direito — velocidade |
| STBY | D8 | D8 (GPIO15) | Enable geral do driver (LOW = motores soltos) |
| BOTÃO START | D12 (INPUT_PULLUP) | D3 (GPIO0, INPUT_PULLUP) | Iniciar a prova |

## Alimentação

| Linha | Origem | Vai para |
|---|---|---|
| 9V (6×AA) | Suporte de pilhas → chave | VM do TB6612 (motores) |
| 5V | Power bank | Pino 5V/VU do Uno ou NodeMCU (lógica) |
| 3V3 | NodeMCU 3V3 | VCC lógico do TB6612 (só na rampa/ESP8266) |
| GND | Comum | GND do TB6612 + GND do Uno/NodeMCU (obrigatório juntar!) |

⚠️ **Nunca** ligue motores na saída 5V do driver junto com o microcontrolador — ruído derruba a lógica. Motores sempre em VM (bateria).
⚠️ **NodeMCU é 3,3 V:** o TB6612 aceita VCC lógico 2,7–5,5 V → alimente o VCC dele com o 3V3 da placa. (O L298N não comutaria com segurança em 3,3 V — por isso o TB6612.)

## Rampa / NodeMCU v3 (extras)

| Sinal | Pino NodeMCU | Função |
|---|---|---|
| IR LINHA (AO) | A0 | TCRT5000 — saída analógica (entrada até 3,3 V) |
| STBY | D8 (GPIO15) | pulldown interno → driver desabilitado no boot (seguro) |

Notas de boot do ESP8266:
- **D3 (GPIO0)** é strap de boot: com o botão de start **pressionado** ao ligar, a placa entra em modo flash. Solte o botão antes de energizar/resetar.
- **D0 (GPIO16)** não tem PWM — usado só para direção (digital).
- PWM: o `setup()` chama `analogWriteRange(255)` para manter a escala 0–255 do `config.h`.

## Sumô (extras)

| Sinal | Pino Uno | Função |
|---|---|---|
| SDA | A4 | Barramento I2C → TCA9548A |
| SCL | A5 | Barramento I2C → TCA9548A |
| TCA9548A CH0 | (no mux) | VL53L0X oponente |
| TCA9548A CH1 | (no mux) | VL53L0X reserva |
| BORDA TRIG | D2 | HC-SR04 apontado para baixo |
| BORDA ECHO | D7 | HC-SR04 apontado para baixo |
