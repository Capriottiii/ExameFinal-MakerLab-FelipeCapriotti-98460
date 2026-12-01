// Monitor de estufa com ESP32
// Exame Final Maker Lab - Felipe Capriotti - RM 98460
// Le temperatura, umidade e luz, classifica o ambiente e avisa com LEDs, LCD, serial e buzzer

// bibliotecas usadas
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHTesp.h>

// pinos do ESP32 (os mesmos da tabela de conexoes)
constexpr uint8_t PIN_DHT = 15;
constexpr uint8_t PIN_LDR = 34;
constexpr uint8_t PIN_LED_VERDE = 25;
constexpr uint8_t PIN_LED_AMARELO = 26;
constexpr uint8_t PIN_LED_VERMELHO = 27;
constexpr uint8_t PIN_BUZZER = 14;
constexpr uint8_t PIN_BOTAO = 13;
constexpr uint8_t PIN_SDA = 21;
constexpr uint8_t PIN_SCL = 22;

// configuracao do LCD 16x2 com modulo I2C
constexpr uint8_t LCD_ENDERECO = 0x27;
constexpr uint8_t LCD_COLUNAS = 16;
constexpr uint8_t LCD_LINHAS = 2;

// tempos em milissegundos
// o DHT22 so atualiza a cada 2s, por isso esse intervalo
constexpr unsigned long INTERVALO_LEITURA_MS = 2000;
constexpr unsigned long DEBOUNCE_MS = 50;
constexpr unsigned long BEEP_LIGADO_MS = 200;
constexpr unsigned long BEEP_DESLIGADO_MS = 300;

// o modulo do LDR no Wokwi manda valor alto no escuro, entao inverto pra luz alta = percentual alto
// se no teste a luz ficar ao contrario, troca pra false
constexpr bool LDR_INVERTIDO = true;
constexpr int ADC_MAXIMO = 4095;

// limites de classificacao da estufa
// temperatura em graus Celsius
constexpr float TEMP_CRITICA_MIN = 15.0;
constexpr float TEMP_CRITICA_MAX = 32.0;
constexpr float TEMP_NORMAL_MIN = 20.0;
constexpr float TEMP_NORMAL_MAX = 28.0;

// umidade em porcentagem
constexpr float UMID_CRITICA_MIN = 50.0;
constexpr float UMID_CRITICA_MAX = 90.0;
constexpr float UMID_NORMAL_MIN = 60.0;
constexpr float UMID_NORMAL_MAX = 80.0;

// luminosidade em porcentagem (0 a 100)
constexpr int LUZ_CRITICA_MIN = 20;
constexpr int LUZ_NORMAL_MIN = 40;
constexpr int LUZ_NORMAL_MAX = 85;

// os tres estados. o numero maior e o pior, isso ajuda a comparar depois
enum Estado : uint8_t { NORMAL = 0, ATENCAO = 1, CRITICO = 2 };

// guarda uma leitura completa dos sensores
struct Leitura {
  float temperatura;
  float umidade;
  int luminosidade;
  bool valida;
};

// objetos dos sensores e do display
DHTesp dht;
LiquidCrystal_I2C lcd(LCD_ENDERECO, LCD_COLUNAS, LCD_LINHAS);

// variaveis de controle do sistema
Estado estadoAtual = NORMAL;
Leitura ultimaLeitura = {0.0, 0.0, 0, false};
bool estadoDefinido = false;
bool alarmeSilenciado = false;
bool buzzerLigado = false;

// controle de tempo com millis() e do botao (debounce)
unsigned long ultimaLeituraMs = 0;
unsigned long ultimaTrocaBuzzerMs = 0;
unsigned long ultimaMudancaBotaoMs = 0;
bool ultimoNivelBotao = HIGH;
bool nivelEstavelBotao = HIGH;

// devolve o nome do estado pra mostrar no LCD e no serial
const char* nomeEstado(Estado estado) {
  switch (estado) {
    case NORMAL:
      return "NORMAL";
    case ATENCAO:
      return "ATENCAO";
    default:
      return "CRITICO";
  }
}

// define se cada pino e entrada ou saida e deixa tudo desligado no inicio
// o botao usa INPUT_PULLUP, entao apertado = LOW
void configurarPinos() {
  pinMode(PIN_LED_VERDE, OUTPUT);
  pinMode(PIN_LED_AMARELO, OUTPUT);
  pinMode(PIN_LED_VERMELHO, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_BOTAO, INPUT_PULLUP);
  digitalWrite(PIN_LED_VERDE, LOW);
  digitalWrite(PIN_LED_AMARELO, LOW);
  digitalWrite(PIN_LED_VERMELHO, LOW);
  digitalWrite(PIN_BUZZER, LOW);
}

// le o LDR (0 a 4095) e converte pra porcentagem
int lerLuminosidade() {
  int bruto = analogRead(PIN_LDR);
  int percentual = map(bruto, 0, ADC_MAXIMO, 0, 100);
  if (LDR_INVERTIDO) {
    percentual = 100 - percentual;
  }
  return constrain(percentual, 0, 100);
}

// confere se a leitura do DHT22 faz sentido (nao e NaN e esta dentro da faixa do sensor)
bool leituraDhtValida(float temperatura, float umidade) {
  return !isnan(temperatura) && !isnan(umidade) &&
         temperatura >= -40.0 && temperatura <= 80.0 &&
         umidade >= 0.0 && umidade <= 100.0;
}

// le todos os sensores e ja marca se a leitura e valida
Leitura lerSensores() {
  Leitura leitura;
  TempAndHumidity dados = dht.getTempAndHumidity();
  leitura.temperatura = dados.temperature;
  leitura.umidade = dados.humidity;
  leitura.luminosidade = lerLuminosidade();
  leitura.valida = leituraDhtValida(leitura.temperatura, leitura.umidade);
  return leitura;
}

// cada funcao classifica uma variavel usando os limites la de cima
Estado classificarTemperatura(float temperatura) {
  if (temperatura < TEMP_CRITICA_MIN || temperatura > TEMP_CRITICA_MAX) {
    return CRITICO;
  }
  if (temperatura >= TEMP_NORMAL_MIN && temperatura <= TEMP_NORMAL_MAX) {
    return NORMAL;
  }
  return ATENCAO;
}

Estado classificarUmidade(float umidade) {
  if (umidade < UMID_CRITICA_MIN || umidade > UMID_CRITICA_MAX) {
    return CRITICO;
  }
  if (umidade >= UMID_NORMAL_MIN && umidade <= UMID_NORMAL_MAX) {
    return NORMAL;
  }
  return ATENCAO;
}

Estado classificarLuminosidade(int luminosidade) {
  if (luminosidade < LUZ_CRITICA_MIN) {
    return CRITICO;
  }
  if (luminosidade >= LUZ_NORMAL_MIN && luminosidade <= LUZ_NORMAL_MAX) {
    return NORMAL;
  }
  return ATENCAO;
}

// o estado do ambiente e o pior entre temperatura, umidade e luz
Estado classificarAmbiente(const Leitura& leitura) {
  Estado pior = classificarTemperatura(leitura.temperatura);
  Estado umidade = classificarUmidade(leitura.umidade);
  Estado luz = classificarLuminosidade(leitura.luminosidade);
  if (umidade > pior) {
    pior = umidade;
  }
  if (luz > pior) {
    pior = luz;
  }
  return pior;
}

// acende so o LED do estado atual
void atualizarLeds(Estado estado) {
  digitalWrite(PIN_LED_VERDE, estado == NORMAL ? HIGH : LOW);
  digitalWrite(PIN_LED_AMARELO, estado == ATENCAO ? HIGH : LOW);
  digitalWrite(PIN_LED_VERMELHO, estado == CRITICO ? HIGH : LOW);
}

// atualiza o estado e os LEDs
// se saiu do critico, libera o silencio pra um proximo critico tocar de novo
void aplicarEstado(Estado novoEstado) {
  if (!estadoDefinido || novoEstado != estadoAtual) {
    Serial.print("Estado: ");
    Serial.println(nomeEstado(novoEstado));
  }
  if (novoEstado != CRITICO) {
    alarmeSilenciado = false;
  }
  estadoAtual = novoEstado;
  estadoDefinido = true;
  atualizarLeds(novoEstado);
}

// buzzer apitando sem usar delay: liga 200ms, desliga 300ms
// so toca se estiver critico e o alarme nao estiver silenciado
void atualizarBuzzer() {
  bool deveTocar = estadoDefinido && estadoAtual == CRITICO && !alarmeSilenciado;
  if (!deveTocar) {
    buzzerLigado = false;
    digitalWrite(PIN_BUZZER, LOW);
    return;
  }
  unsigned long agora = millis();
  unsigned long espera = buzzerLigado ? BEEP_LIGADO_MS : BEEP_DESLIGADO_MS;
  if (agora - ultimaTrocaBuzzerMs >= espera) {
    buzzerLigado = !buzzerLigado;
    digitalWrite(PIN_BUZZER, buzzerLigado ? HIGH : LOW);
    ultimaTrocaBuzzerMs = agora;
  }
}

// escreve uma linha do LCD completando com espacos pra apagar o texto antigo
void escreverLinha(uint8_t linha, const char* texto) {
  char buffer[LCD_COLUNAS + 1];
  snprintf(buffer, sizeof(buffer), "%-16s", texto);
  lcd.setCursor(0, linha);
  lcd.print(buffer);
}

// linha 1: temperatura, umidade e luz | linha 2: estado (e MUDO se silenciado)
void mostrarLcd() {
  char linha1[24];
  char linha2[24];
  snprintf(linha1, sizeof(linha1), "T%.1fC U%.0f%% L%d%%",
           ultimaLeitura.temperatura, ultimaLeitura.umidade,
           ultimaLeitura.luminosidade);
  snprintf(linha2, sizeof(linha2), "%s%s", nomeEstado(estadoAtual),
           alarmeSilenciado ? " MUDO" : "");
  escreverLinha(0, linha1);
  escreverLinha(1, linha2);
}

// mostra aviso no LCD quando a leitura do DHT22 vem invalida
void mostrarErroLcd() {
  escreverLinha(0, "Leitura invalida");
  escreverLinha(1, estadoDefinido ? nomeEstado(estadoAtual) : "Aguardando...");
}

// manda as leituras e o estado pro monitor serial
void mostrarSerial() {
  char mensagem[96];
  snprintf(mensagem, sizeof(mensagem),
           "T=%.1fC U=%.1f%% L=%d%% -> %s%s",
           ultimaLeitura.temperatura, ultimaLeitura.umidade,
           ultimaLeitura.luminosidade, nomeEstado(estadoAtual),
           alarmeSilenciado ? " (alarme silenciado)" : "");
  Serial.println(mensagem);
}

// faz uma leitura completa. se for invalida, descarta e mantem o ultimo estado
void processarLeitura() {
  Leitura leitura = lerSensores();
  if (!leitura.valida) {
    Serial.println("Leitura invalida do DHT22, mantendo ultimo estado");
    mostrarErroLcd();
    return;
  }
  ultimaLeitura = leitura;
  aplicarEstado(classificarAmbiente(leitura));
  mostrarLcd();
  mostrarSerial();
}

// funcao do botao: so funciona no critico
// primeiro aperto silencia o buzzer (LED vermelho continua aceso), segundo aperto reativa
void alternarAlarme() {
  if (estadoAtual != CRITICO) {
    return;
  }
  alarmeSilenciado = !alarmeSilenciado;
  buzzerLigado = false;
  digitalWrite(PIN_BUZZER, LOW);
  if (alarmeSilenciado) {
    Serial.println("Alarme sonoro silenciado pelo botao");
  } else {
    Serial.println("Alarme sonoro reativado pelo botao");
  }
  mostrarLcd();
}

// le o botao com debounce de 50ms pra nao contar aperto duplicado
// so age quando o botao muda pra apertado
void verificarBotao() {
  bool nivel = digitalRead(PIN_BOTAO);
  unsigned long agora = millis();
  if (nivel != ultimoNivelBotao) {
    ultimoNivelBotao = nivel;
    ultimaMudancaBotaoMs = agora;
  }
  if (agora - ultimaMudancaBotaoMs >= DEBOUNCE_MS && nivel != nivelEstavelBotao) {
    nivelEstavelBotao = nivel;
    if (nivelEstavelBotao == LOW) {
      alternarAlarme();
    }
  }
}

// roda uma vez quando liga
void setup() {
  Serial.begin(115200);
  configurarPinos();
  Wire.begin(PIN_SDA, PIN_SCL);
  lcd.init();
  lcd.backlight();
  dht.setup(PIN_DHT, DHTesp::DHT22);
  escreverLinha(0, "Monitor Estufa");
  escreverLinha(1, "Iniciando...");
  ultimaLeituraMs = millis();
}

// roda sempre: botao e buzzer ficam sendo checados toda hora, e a leitura so a cada 2s (millis)
void loop() {
  verificarBotao();
  unsigned long agora = millis();
  if (agora - ultimaLeituraMs >= INTERVALO_LEITURA_MS) {
    ultimaLeituraMs = agora;
    processarLeitura();
  }
  atualizarBuzzer();
}