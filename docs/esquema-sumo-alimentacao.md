# Esquema de Alimentação — Robô SUMÔ (2×9V + TB6612FNG)

> **Fontes separadas:** uma pilha 9V para a lógica, duas pilhas 9V **em paralelo** para os motores.
> Driver: TB6612FNG (VM máx. 15V — por isso as pilhas de motor são em paralelo, nunca em série).

## Visão geral

```
FONTE DA LÓGICA                                FONTE DOS MOTORES
(1 pilha 9V)                                   (2 pilhas 9V em PARALELO)

  B1 9V ──[chave S1]──> VIN do Uno              B2 // B3 ──[chave S2]──> VM do TB6612
    │(−)                                          │(−)                     │(+)
    │                                        C4 100µF/25V            C3 470µF/25V
    │                                             │(+)                     │(+)
    │                                             └──────── (lado +) ──────┘
    │
  ──┴──────────────── GND COMUM (barramento único) ────────────┴──────────
                                       │
                       TB6612 OUT A ──> M1 12V ══ C5 cerâmico (nos terminais)
                       TB6612 OUT B ──> M2 9V  ══ C6 cerâmico (nos terminais)
                       5V do Uno ──> TCA9548A, VL53L0X ×2, HC-SR04
```

## Ligações — fonte da lógica (B1)

| De | Para | Observação |
|---|---|---|
| B1 (+) | Chave S1 (entrada) | Chave geral da lógica |
| S1 (saída) | VIN do Uno | **Pelo VIN, não pelo jack de 5V** (permite regulagem interna) |
| C2 100µF/25V (+) | VIN do Uno | Perto do pino VIN |
| C2 100µF/25V (−) | GND | Perna longa no lado de tensão maior |
| 5V do Uno | TCA9548A VCC, VL53L0X (Vin), HC-SR04 (VCC) | Sensores alimentados pelo Uno |
| GND do Uno | GND dos sensores + TCA9548A | E ligado ao barramento comum (abaixo) |

## Ligações — fonte dos motores (B2 // B3)

| De | Para | Observação |
|---|---|---|
| B2 (+) ↔ B3 (+) | Ligados entre si | **Paralelo: + com +** |
| B2 (−) ↔ B3 (−) | Ligados entre si | **Paralelo: − com −** |
| B2/B3 (+) | Chave S2 (entrada) | Chave geral dos motores |
| S2 (saída) | VM do TB6612 | Alimentação dos motores |
| C3 470µF/25V (+) | VM do TB6612 | **O mais perto possível dos pinos VM/GND do driver** |
| C3 470µF/25V (−) | GND | |
| C4 100µF/25V (+) | B2/B3 (+), junto da chave | Segunda camada de reserva |
| C4 100µF/25V (−) | GND | |

## Ligações — TB6612FNG

| TB6612 | Para |
|---|---|
| VM | S2 (positivo das pilhas B2/B3) |
| VCC | 5V do Uno (lógica) |
| GND (x2, se houver) | Barramento comum |
| PWMA | D3 (PWM) — ver `sumo/config.h` |
| AIN1 | D5 |
| AIN2 | D6 |
| PWMB | D11 (PWM) |
| BIN1 | D9 |
| BIN2 | D10 |
| STBY | D8 |
| AO1 / AO2 | Motor esquerdo (M1 12V) |
| BO1 / BO2 | Motor direito (M2 9V) |
| GND dos sinais | GND do Uno (obrigatório!) |

## GND comum — a ligação mais importante

Um único barramento (fio grosso) unindo:

- (−) da pilha B1
- (−) das pilhas B2/B3
- GND do Uno
- GND do TB6612 (VM e VCC)
- GND dos capacitores C2, C3, C4

**Sem isso, os sinais PWM não têm referência e nada funciona** (regra nº 1 de `esquema-sumo.md`).

## Motores

| De | Para | Observação |
|---|---|---|
| AO1/AO2 do TB6612 | Motor esquerdo (12V) | |
| BO1/BO2 do TB6612 | Motor direito (9V) | |
| C5 cerâmico | Terminais do motor esquerdo | Já instalado — manter |
| C6 cerâmico | Terminais do motor direito | Já instalado — manter |

⚠️ Motores diferentes (12V vs 9V): calibrar PWM por canal no `sumo/config.h` para andar em linha reta.

## Capacitores — o que usar e o que guardar

| Componente | Uso |
|---|---|
| C3 470µF/25V | ✅ VM do TB6612 (perto do driver) |
| C4 100µF/25V | ✅ Barramento das pilhas de motor |
| C2 100µF/25V | ✅ VIN do Uno |
| C5/C6 cerâmicos | ✅ Terminais dos motores (já instalados) |
| 2× 220µF/4V | ❌ Guardar — nominal 4V < 9V, estoura |
| 2× 100µF/4V | ❌ Guardar — idem |
| Varistor 7D K230 | ❌ Guardar — é proteção para rede 230V AC, inútil em 9V |

## Polaridade e segurança

1. Eletrolíticos: perna longa (+) no lado de tensão mais alta; (−) no GND. Inverter estoura.
2. Ligar as baterias SÓ depois de conferir toda a polaridade.
3. Chaves S1 e S2 independentes: ligar a lógica antes dos motores (e desligar na ordem inversa).
4. Limitações esperadas: empurrão curto funciona; disputa de força prolongada derruba a tensão das pilhas de motor. Se resetar, reduza `VEL_ATAQUE` em `sumo/config.h`.

## Diagrama interativo

Tentativa de projeto QElectroTech em `esquema-sumo-alimentacao.qet` (formato 0.100). Se não abrir corretamente na sua versão Flatpak, use este documento como referência.
