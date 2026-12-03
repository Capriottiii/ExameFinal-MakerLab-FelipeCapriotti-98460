# ExameFinal-MakerLab-FelipeCapriotti-98460

**Dispositivo inteligente de monitoramento ambiental para estufa, com ESP32 e TinyML**

Exame Final da disciplina **Project-Based Maker Lab – 2026.2**, usando OpenSCAD, Wokwi, ESP32 e Edge Impulse.

| | |
|---|---|
| **Autor** | Felipe Capriotti da Silva Santos |
| **RM** | RM:98460 |
| **Turma** | 4ESPX |
| **Modalidade TinyML** | **A**: Wokwi online, classificação por regras no ESP32, modelo demonstrado no Edge Impulse e comparação das duas abordagens |
| **Entrega** | 04/12/2026, 23h59 |

---

## Links do projeto

| Item | Link |
|---|---|
| Projeto no Wokwi | [wokwi link](https://wokwi.com/projects/482157540650900481) |
| Projeto no Edge Impulse | [link edge](https://studio.edgeimpulse.com/studio/1179626) |
| Quadro Kanban (Trello) | https://trello.com/b/S7V2dlHq/examegsmakerlabrm98460 |
| Documentação PDF | `05_documentacao` |
| Vídeo no YouTube | https://www.youtube.com/watch?v=z6UOwVif-hk |

---

## Contexto

Em uma estufa, pequenas variações de temperatura, umidade e luz afetam o crescimento das plantas, favorecem fungos e podem destruir uma produção em poucas horas. Nem sempre há alguém acompanhando o ambiente o tempo todo.

Este projeto é um protótipo virtual de um dispositivo que lê essas três grandezas, classifica a situação em **NORMAL**, **ATENÇÃO** ou **CRÍTICO** e avisa o responsável por LEDs, display LCD, Monitor Serial e buzzer. Em paralelo, um modelo de TinyML treinado com dataset próprio faz a mesma classificação, e os resultados das duas abordagens são comparados.

## Objetivos

- Projetar e modelar em 3D uma caixa (base e tampa removível) para acomodar a eletrônica.
- Simular em Wokwi um circuito com ESP32 que monitora temperatura, umidade e luminosidade.
- Classificar o ambiente em três estados e sinalizá-los com LEDs, display, serial e buzzer.
- Permitir silenciar o alarme pelo botão sem apagar o alerta visual.
- Treinar um modelo TinyML no Edge Impulse com dataset próprio e comparar com a classificação por regras.
- Documentar, testar e gerenciar o projeto de forma organizada e rastreável.

---

## Tecnologias

| Área | Ferramenta |
|---|---|
| Modelagem 3D | OpenSCAD |
| Simulação e firmware | Wokwi, ESP32 (Arduino framework), C++ |
| TinyML | Edge Impulse |
| Gerenciamento | Trello |
| Versionamento | Git e GitHub |
| Dataset | Script em Python (dados sintéticos) |

## Componentes

| Componente | Função |
|---|---|
| ESP32 DevKit | Microcontrolador |
| DHT22 | Temperatura e umidade |
| LDR (módulo) | Luminosidade |
| LED verde, amarelo e vermelho | Indicação do estado |
| Resistores de 220 Ω | Limitação de corrente dos LEDs |
| Buzzer | Alerta sonoro no estado crítico |
| Push-button | Silenciar o buzzer |
| LCD 16x2 com I2C | Exibição das leituras e do estado |

## Conexões
A tabela completa, com alimentação e GND, fica em `02_eletronica/tabela_conexoes.md`.

---

## Critérios de classificação

Os limites foram pensados para uma estufa de hortaliças e folhosas. **O estado do ambiente é o pior estado entre as três variáveis.**

| Estado | Temperatura | Umidade | Luminosidade | Saída |
|---|---|---|---|---|
| NORMAL | 20 a 28 °C | 60 a 80 % | 40 a 85 % | LED verde |
| ATENÇÃO | 15 a 20 °C ou 28 a 32 °C | 50 a 60 % ou 80 a 90 % | 20 a 40 % ou acima de 85 % | LED amarelo |
| CRÍTICO | abaixo de 15 °C ou acima de 32 °C | abaixo de 50 % ou acima de 90 % | abaixo de 20 % | LED vermelho + buzzer |


## Comportamento do sistema

- As leituras são feitas com `millis()`, sem `delay()` bloqueante.
- Leituras inválidas (por exemplo, `NaN` do DHT22) são descartadas, e o sistema mantém o último estado válido.
- O display e o Monitor Serial mostram temperatura, umidade, luminosidade e o estado.
- No estado **CRÍTICO**, o LED vermelho acende e o buzzer toca.
- O botão **silencia o buzzer**, e o LED vermelho continua aceso.
- Se o ambiente voltar ao normal e depois ficar crítico de novo, o **alerta sonoro é reativado**.



---

## Modelagem 3D

Caixa paramétrica feita em OpenSCAD, com módulos separados para base, tampa, pilares de fixação e aberturas.

- Base e tampa removível.
- Abertura para USB.
- Janela para o display LCD 16x2.
- Furos para os 3 LEDs e para o botão.
- Aberturas para o DHT22 e para o LDR.
- Pilares para parafusos.
- Nome e RM incorporados à peça.

Dimensões principais: 
01_modelagem_3D/medidas.md
---

## Estrutura do repositório

```
ExameFinal-MakerLab-FelipeCapriotti-98460/
├── README.md
├── 01_modelagem_3D/      código .scad, STLs e imagens
├── 02_eletronica/        código do ESP32, projeto Wokwi, tabela de conexões e prints
├── 03_tinyml/            dataset, scripts, modelo exportado, métricas e prints
├── 04_kanban/            prints do Trello (início, meio e fim)
├── 05_documentacao/      relatório em PDF
└── 06_testes/            evidências dos testes
```
---

## Gerenciamento

O projeto foi organizado em um quadro Trello com as colunas **Backlog, A fazer, Em andamento, Em testes e Concluído**. Os prints do planejamento inicial, do desenvolvimento intermediário e da finalização estão em `04_kanban/`.

## Declaração de uso de IA generativa

Foi utilizada IA generativa (Claude, da Anthropic) como apoio em:  rascunho da estrutura do README, Apoio também na montagem e estruturação dos componentes presentes no PDF, melhorando modelo OPENSCAD com selecionamento de impressão e visao dele junto e explodido, ajuste nas medidas que estavam desalinhadas, ajuste de documentação de codigo main.ino  Na parte inteira de tinyML ajudando nos scripts e como mexo na ferramenta. é importante falar que a acuracia do modelo e os refinos foram minha pessoa que editou. Não houve interferencia de IA para tentativa de melhores modelos de classificacao

## Referências

- Documentação do OpenSCAD: https://openscad.org/documentation.html
- Documentação do Wokwi: https://docs.wokwi.com
- Documentação do Edge Impulse: https://docs.edgeimpulse.com
- Datasheet do DHT22
- Documentação do ESP32 (Espressif)

---

Autor: **Felipe Capriotti** · RM **98460**
