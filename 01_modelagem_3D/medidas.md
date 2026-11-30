# Tabela de medidas da caixa – Monitor Ambiental ESP32

**Autor:** Felipe Capriotti | **RM:** 98460
**Arquivo-fonte:** `caixa_monitor_ambiental.scad` (todas as medidas em **milímetros**)

> **Origem das coordenadas:** centro da caixa em planta (x = comprimento, y = largura).
> x positivo para a direita, y positivo para a parte de trás (onde fica o LCD).
> z = 0 é o fundo externo da base.

---

## 1. Dimensões gerais da caixa

| Item | Parâmetro no código | Valor |
|---|---|---|
| Comprimento externo | `ext_x` | 124,8 mm |
| Largura externa | `ext_y` | 84,8 mm |
| Altura da base | `base_h` | 42,4 mm |
| Espessura da tampa | `tampa_e` | 3 mm |
| **Altura externa total (fechada)** | `base_h + tampa_e` | **45,4 mm** |
| Comprimento interno útil | `int_x` | 120 mm |
| Largura interna útil | `int_y` | 80 mm |
| Altura interna útil | `int_z` | 40 mm |
| Espessura das paredes | `parede` | 2,4 mm |
| Espessura do fundo | `piso` | 2,4 mm |
| Raio dos cantos externos | `raio` | 3 mm |

## 2. Encaixe entre base e tampa

| Item | Parâmetro | Valor |
|---|---|---|
| Folga de encaixe | `folga` | 0,3 mm |
| Espessura da aba da tampa | `aba_e` | 1,6 mm |
| Altura da aba da tampa | `aba_h` | 3 mm |
| Medida externa da aba | `int_x/int_y - 2·folga` | 119,4 × 79,4 mm |

## 3. Fixação (parafusos M3)

| Item | Parâmetro | Valor |
|---|---|---|
| Quantidade de parafusos | – | 4 (um em cada canto) |
| Posição dos postes (x, y) | `poste_pos` | (±56,7 ; ±36,7) mm |
| Diâmetro do poste na base | `poste_d` | 7 mm |
| Furo-guia no poste (autorrosqueante) | `piloto_d` | 2,6 mm |
| Profundidade do furo-guia | `piloto_h` | 12 mm |
| Furo passante na tampa | `furo_tampa` | 3,4 mm |
| Rebaixo cônico da cabeça (topo da tampa) | `furo_tampa + 3,4` | 6,8 mm |
| Parafuso sugerido | – | M3 × 12 mm |

## 4. ESP32 DevKit (base)

| Item | Parâmetro | Valor |
|---|---|---|
| Placa (comprimento × largura × espessura) | `esp_pcb` | 51,5 × 28,5 × 1,6 mm |
| Altura do apoio sob a placa | `esp_standoff` | 4,5 mm |
| Posição da borda esquerda da placa (x) | – | −58,5 mm |
| Posição da borda direita da placa (x) | – | −7,0 mm |
| Apoios nas pontas da placa | – | 2 peças de 4 × 10 × 4,5 mm |
| Guias laterais | – | 4 peças de 8 × 1,6 mm, altura 8,6 mm |
| Folga entre a placa e as guias | – | 0,4 mm |
| Batente (lado oposto ao USB) | – | 1,6 × 10 mm, altura 8,6 mm |
| **Abertura USB (largura × altura)** | `usb_larg × usb_alt` | **14 × 9 mm** |
| Posição da abertura USB | parede esquerda | centro em y = 0; z de 5,3 a 14,3 mm |

## 5. Sensor DHT22 (base, parede direita)

| Item | Parâmetro | Valor |
|---|---|---|
| Corpo do sensor (espessura × largura × altura) | `dht_corpo` | 7,7 × 15,1 × 25 mm |
| Altura da base do sensor acima do piso | `dht_base_z` | 9 mm (z = 11,4 mm) |
| Topo do sensor | – | z = 36,4 mm |
| Largura do alojamento (corpo + folga) | – | 15,9 mm |
| Guias laterais | – | 10 × 1,6 mm, altura 34 mm |
| Trilhos de apoio | – | 2,4 mm de largura, altura 9 mm |
| Batente traseiro | – | 1,6 × 15,9 mm, altura 24 mm |
| Aletas de ventilação | – | 5 aletas de 1,8 mm (passo 3 mm) |
| Altura das aletas | – | 19 mm (z de 14,4 a 33,4 mm) |

## 6. Display LCD 16x2 I2C (tampa)

| Item | Parâmetro | Valor |
|---|---|---|
| Placa do LCD | `lcd_pcb` | 80 × 36 mm |
| Distância entre furos de fixação | `lcd_furos` | 75 × 31 mm |
| **Janela visível (largura × altura)** | `lcd_janela` | **66 × 17,5 mm** |
| Centro do LCD na tampa (x, y) | `lcd_pos` | (0 ; 17) mm |
| Janela: faixa em x | – | −33 a +33 mm |
| Janela: faixa em y | – | 8,25 a 25,75 mm |
| Postes de fixação sob a tampa | – | 4 × Ø 6 mm, altura 5 mm |
| Furo-guia dos postes | `piloto_d` | 2,6 mm |

## 7. LEDs (tampa)

| Item | Parâmetro | Valor |
|---|---|---|
| Diâmetro do furo (LED 5 mm) | `led_d` | 5,2 mm |
| Posição do LED verde (x, y) | `led_x[0]` | (−48 ; −20) mm |
| Posição do LED amarelo (x, y) | `led_x[1]` | (−30 ; −20) mm |
| Posição do LED vermelho (x, y) | `led_x[2]` | (−12 ; −20) mm |
| Distância entre LEDs | – | 18 mm |
| Anel de fixação sob a tampa | `led_boss_d` | Ø 8 mm, altura 4 mm |

## 8. Botão, LDR e buzzer (tampa)

| Componente | Item | Valor |
|---|---|---|
| **Botão** | Posição (x, y) | (12 ; −20) mm |
| | Diâmetro do furo (botão de painel 12 mm) | 12,2 mm |
| **LDR** | Posição (x, y) | (32 ; −20) mm |
| | Diâmetro do furo (LDR 5 mm) | 5,6 mm |
| | Anel de apoio sob a tampa | Ø 9 mm, altura 4 mm |
| **Buzzer** | Posição (x, y) | (48 ; −20) mm |
| | Encaixe interno do anel (buzzer 12 mm) | Ø 12,4 mm |
| | Anel externo sob a tampa | Ø 16 mm, altura 5 mm |
| | Furos de som | 7 furos de Ø 1,8 mm (1 central + 6 a 3,2 mm do centro) |

## 9. Identificação gravada nas peças

| Local | Texto | Tamanho | Profundidade |
|---|---|---|---|
| Face superior da tampa | `FELIPE CAPRIOTTI - RM 98460` | 4 mm, em y = −35,5 | 0,6 mm |
| Rótulos da tampa | NORMAL, ATENCAO, CRITICO, SILENCIAR, LDR, BUZZER | 2,4 mm, em y = −28 (BUZZER em y = −30,5) | 0,6 mm |
| Fundo externo da base | `FC - RM 98460` | 7 mm | 0,6 mm |
| Fundo externo da base | `MONITOR AMBIENTAL ESP32` | 4 mm | 0,6 mm |

---

## 10. Resumo das principais dimensões

| Peça | Comprimento | Largura | Altura |
|---|---|---|---|
| Base | 124,8 mm | 84,8 mm | 42,4 mm |
| Tampa (placa) | 124,8 mm | 84,8 mm | 3 mm (+ aba de 3 mm para baixo) |
| Caixa fechada | 124,8 mm | 84,8 mm | 45,4 mm |
| Espaço interno útil | 120 mm | 80 mm | 40 mm |