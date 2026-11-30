#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHTesp.h>

constexpr uint8_t PIN_DHT = 15;
constexpr uint8_t PIN_LDR = 34;
constexpr uint8_t PIN_LED_VERDE = 25;
constexpr uint8_t PIN_LED_AMARELO = 26;
constexpr uint8_t PIN_LED_VERMELHO = 27;
constexpr uint8_t PIN_BUZZER = 14;
constexpr uint8_t PIN_BOTAO = 13;
constexpr uint8_t PIN_SDA = 21;
constexpr uint8_t PIN_SCL = 22;

constexpr uint8_t LCD_ENDERECO = 0x27;
constexpr uint8_t LCD_COLUNAS = 16;
constexpr uint8_t LCD_LINHAS = 2;

constexpr unsigned long INTERVALO_LEITURA_MS = 2000;
constexpr unsigned long DEBOUNCE_MS = 50;
constexpr unsigned long BEEP_LIGADO_MS = 200;
constexpr unsigned long BEEP_DESLIGADO_MS = 300;

constexpr bool LDR_INVERTIDO = true;
constexpr int ADC_MAXIMO = 4095;

constexpr float TEMP_CRITICA_MIN = 15.0;
constexpr float TEMP_CRITICA_MAX = 32.0;
constexpr float TEMP_NORMAL_MIN = 20.0;
constexpr float TEMP_NORMAL_MAX = 28.0;

constexpr float UMID_CRITICA_MIN = 50.0;
constexpr float UMID_CRITICA_MAX = 90.0;
constexpr float UMID_NORMAL_MIN = 60.0;
constexpr float UMID_NORMAL_MAX = 80.0;

constexpr int LUZ_CRITICA_MIN = 20;
constexpr int LUZ_NORMAL_MIN = 40;
constexpr int LUZ_NORMAL_MAX = 85;

enum Estado : uint8_t { NORMAL = 0, ATENCAO = 1, CRITICO = 2 };

struct Leitura {
  float temperatura;
  float umidade;
  int luminosidade;
  bool valida;
};

DHTesp dht;
LiquidCrystal_I2C lcd(LCD_ENDERECO, LCD_COLUNAS, LCD_LINHAS);

Estado estadoAtual = NORMAL;
Leitura ultimaLeitura = {0.0, 0.0, 0, false};
bool estadoDefinido = false;
bool alarmeSilenciado = false;
bool buzzerLigado = false;

unsigned long ultimaLeituraMs = 0;
unsigned long ultimaTrocaBuzzerMs = 0;
unsigned long ultimaMudancaBotaoMs = 0;
bool ultimoNivelBotao = HIGH;
bool nivelEstavelBotao = HIGH;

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

int lerLuminosidade() {
  int bruto = analogRead(PIN_LDR);
  int percentual = map(bruto, 0, ADC_MAXIMO, 0, 100);
  if (LDR_INVERTIDO) {
    percentual = 100 - percentual;
  }
  return constrain(percentual, 0, 100);
}

bool leituraDhtValida(float temperatura, float umidade) {
  return !isnan(temperatura) && !isnan(umidade) &&
         temperatura >= -40.0 && temperatura <= 80.0 &&
         umidade >= 0.0 && umidade <= 100.0;
}

Leitura lerSensores() {
  Leitura leitura;
  TempAndHumidity dados = dht.getTempAndHumidity();
  leitura.temperatura = dados.temperature;
  leitura.umidade = dados.humidity;
  leitura.luminosidade = lerLuminosidade();
  leitura.valida = leituraDhtValida(leitura.temperatura, leitura.umidade);
  return leitura;
}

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

void atualizarLeds(Estado estado) {
  digitalWrite(PIN_LED_VERDE, estado == NORMAL ? HIGH : LOW);
  digitalWrite(PIN_LED_AMARELO, estado == ATENCAO ? HIGH : LOW);
  digitalWrite(PIN_LED_VERMELHO, estado == CRITICO ? HIGH : LOW);
}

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

void escreverLinha(uint8_t linha, const char* texto) {
  char buffer[LCD_COLUNAS + 1];
  snprintf(buffer, sizeof(buffer), "%-16s", texto);
  lcd.setCursor(0, linha);
  lcd.print(buffer);
}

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

void mostrarErroLcd() {
  escreverLinha(0, "Leitura invalida");
  escreverLinha(1, estadoDefinido ? nomeEstado(estadoAtual) : "Aguardando...");
}

void mostrarSerial() {
  char mensagem[96];
  snprintf(mensagem, sizeof(mensagem),
           "T=%.1fC U=%.1f%% L=%d%% -> %s%s",
           ultimaLeitura.temperatura, ultimaLeitura.umidade,
           ultimaLeitura.luminosidade, nomeEstado(estadoAtual),
           alarmeSilenciado ? " (alarme silenciado)" : "");
  Serial.println(mensagem);
}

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

void loop() {
  verificarBotao();
  unsigned long agora = millis();
  if (agora - ultimaLeituraMs >= INTERVALO_LEITURA_MS) {
    ultimaLeituraMs = agora;
    processarLeitura();
  }
  atualizarBuzzer();
}