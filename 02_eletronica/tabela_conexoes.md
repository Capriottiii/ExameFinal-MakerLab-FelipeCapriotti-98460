# Tabela de conexões

| Componente | Pino do componente | Pino do ESP32 | Observação |
|---|---|---|---|
| DHT22 | VCC | 3V3 | Alimentação |
| DHT22 | SDA (dados) | GPIO 15 | Leitura digital |
| DHT22 | GND | GND | |
| LDR (módulo) | VCC | 3V3 | Alimentação |
| LDR (módulo) | AO | GPIO 34 | Entrada analógica (ADC1, só entrada) |
| LDR (módulo) | GND | GND | |
| LED verde | Anodo, via resistor R1 de 220 Ω | GPIO 25 | Estado NORMAL |
| LED verde | Catodo | GND | |
| LED amarelo | Anodo, via resistor R2 de 220 Ω | GPIO 26 | Estado ATENÇÃO |
| LED amarelo | Catodo | GND | |
| LED vermelho | Anodo, via resistor R3 de 220 Ω | GPIO 27 | Estado CRÍTICO |
| LED vermelho | Catodo | GND | |
| Buzzer | Pino 2 (sinal) | GPIO 14 | Alerta sonoro |
| Buzzer | Pino 1 | GND | |
| Push-button | Terminal 1 | GPIO 13 | INPUT_PULLUP, pressionado = LOW |
| Push-button | Terminal 2 | GND | |
| LCD 16x2 I2C | VCC | 5V | Alimentação |
| LCD 16x2 I2C | GND | GND | |
| LCD 16x2 I2C | SDA | GPIO 21 | I2C, endereço 0x27 |
| LCD 16x2 I2C | SCL | GPIO 22 | I2C |

## Bibliotecas

| Biblioteca | Uso |
|---|---|
| DHT sensor library for ESPx | Leitura do DHT22 |
| LiquidCrystal I2C | Controle do LCD 16x2 |