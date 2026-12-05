/*
 * ============================================================================
 * KJ66 MINI-FADEC v1.3 - ESP32-WROOM-32 (Dual-Core Real-Time + Passive Web)
 * ============================================================================
 * Arquitetura:
 *  - Core 1 (APP_CPU - 100 Hz): Máquina de estados da turbina KJ66, leitura RPM
 *    por interrupção externa (IRAM_ATTR, até 140k+ RPM, 2 pulsos/volta),
 *    ADC1 analógico (EGT de bancada), sinal RC (1000-2000us), controle PI +
 *    Slew-Rate da bomba (LEDC 20kHz), starter, glow plug, válvula de gás,
 *    NVS (Preferences) e OLED 0.96".
 *  - Core 0 (PRO_CPU - 5 Hz / 200ms): Wi-Fi AP (FADEC_AP), página embutida
 *    no firmware e envio passivo via WebSocket (/ws).
 *
 * Bibliotecas necessárias (Arduino IDE / PlatformIO):
 *  - ESPAsyncWebServer & AsyncTCP (versão ESP32Async - para Core 3.x)
 *  - Adafruit_GFX & Adafruit_SSD1306
 *  - Preferences (nativa do core ESP32 Arduino)
 *
 * Alterações v1.3:
 *  - Substituída biblioteca driver/pulse_cnt.h por interrupção externa nativa
 *    (attachInterrupt + IRAM_ATTR) no GPIO 34, dimensionada para até 140k RPM
 *    com 2 pulsos por volta (4.667 Hz).
 *  - Mantida leitura analógica de EGT no GPIO 33 (ADC1_CH5), sem conflito Wi-Fi.
 * ============================================================================
 */

#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Preferences.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "index_html.h"

// ============================================================================
// 1. DEFINIÇÃO DE PINOS (ESP32 DevKit V1 / WROOM-32)
// ============================================================================
#define PIN_RPM_SENSOR     34   // Entrada ótica RPM (Interrupção externa) - Usar divisor 5V->3.3V!
#define PIN_RC_INPUT       35   // Entrada PWM do receptor RC (1000-2000 us)
#define PIN_VBAT_ADC       32   // Divisor de tensão bateria LiPo 3S (ADC1_CH4, ex: 10k / 3.3k)
#define PIN_EGT_ADC        33   // Entrada analógica EGT de bancada (ADC1_CH5 - máx. 3.3V, não conflita com Wi-Fi)

// Saídas de Potência / Atuadores
#define PIN_PUMP_PWM       25   // MOSFET Bomba de Querosene (LEDC 20 kHz)
#define PIN_STARTER_PWM    26   // ESC Brushless (50 Hz, 1000-2000us) ou MOSFET Starter
#define PIN_GLOW_PLUG      27   // Relé / MOSFET Vela Glow ou Ignitor Cerâmico
#define PIN_GAS_VALVE      14   // Solenoide de Gás Propano/Butano

// Display OLED 0.96" I2C (SSD1306 128x64)
#define OLED_SDA           21
#define OLED_SCL           22
#define SCREEN_WIDTH       128
#define SCREEN_HEIGHT      64
#define OLED_ADDR          0x3C

// ============================================================================
// 2. CONFIGURAÇÕES DE HARDWARE, ADC E PERIFÉRICOS
// ============================================================================
#define PULSES_PER_REV     2      // 2 pulsos por volta (até 140.000 RPM = 4.667 Hz)
#define RPM_MAX_LIMIT      145000 // Limite superior de sanidade de leitura (RPM)
#define RPM_MIN_PULSE_US   150    // Filtro anti-ruído ISR: 150 us (~200.000 RPM máx. com 2 pulsos/volta)

// Conversão analógica de EGT na bancada (ex.: potenciômetro 0-3.3V -> 25°C a 900°C)
#define EGT_ADC_MIN_MV     0.0f
#define EGT_ADC_MAX_MV     3300.0f
#define EGT_TEMP_MIN_C     25.0f
#define EGT_TEMP_MAX_C     900.0f

// Canais LEDC PWM
#define LEDC_CH_PUMP       0
#define LEDC_FREQ_PUMP     20000 // 20 kHz silencioso para bomba escovada
#define LEDC_RES_PUMP      10    // 10 bits (0 - 1023)

#define LEDC_CH_STARTER    2
#define LEDC_FREQ_STARTER  50    // 50 Hz padrão ESC aeromodelo
#define LEDC_RES_STARTER   16    // 16 bits (0 - 65535)

// Rede Wi-Fi Access Point
const char* AP_SSID = "FADEC_AP";
const char* AP_PASS = ""; // Mínimo 8 caracteres (ou "" para rede aberta)

// Modo passivo estrito: ESP32 apenas envia telemetria; ignora comandos do navegador
const bool WEB_PASSIVE_ONLY = true;

// ============================================================================
// 3. ESTRUTURAS DE DADOS COMPARTILHADAS (CORE 1 <-> CORE 0)
// ============================================================================
enum FadecState : uint8_t {
  STATE_OFF = 0,
  STATE_PREHEAT,
  STATE_IGNITION,
  STATE_RAMPUP,
  STATE_RUNNING,
  STATE_COOLING,
  STATE_ERROR
};

struct FadecConfig {
  float pumpStartPwm;
  float idleRpmK;
  float maxRpmK;
  float egtMaxCutoff;
  float rampUpRate;
  float rampDownRate;
};

struct TelemetrySnapshot {
  uint32_t rpm;
  float egt;
  float vbat;
  uint8_t battPct;
  float radioPct;
  uint16_t rcPulseUs;
  float pumpPwm;
  FadecState state;
  bool starterOn;
  bool glowOn;
  bool gasOn;
  char faultReason[64];
};

// Instâncias globais
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
AsyncWebServer server(80);
AsyncWebSocket ws("/ws");
Preferences prefs;

SemaphoreHandle_t telemetryMutex;
TelemetrySnapshot sharedTelemetry;
FadecConfig cfg;

// Variáveis da interrupção do sinal RC
volatile uint32_t rcRiseTime = 0;
volatile uint16_t rcPulseWidthUs = 1000;
volatile uint32_t rcLastValidMs = 0;

// Variáveis da interrupção do sensor de RPM (até 140k RPM, 2 pulsos/volta)
portMUX_TYPE rpmMux = portMUX_INITIALIZER_UNLOCKED;
volatile uint32_t rpmPulseCounter = 0;
volatile uint32_t rpmLastEdgeUs = 0;

FadecState currentState = STATE_OFF;
float currentPumpPwm = 0.0f;
float currentEgt = 25.0f;
uint32_t currentRpm = 0;
float currentVbat = 11.8f;
uint32_t stateEnterMs = 0;
char activeFault[64] = "";
float piIntegral = 0.0f;

// ============================================================================
// 4. INTERRUPÇÕES EXTERNAS (RC E SENSOR DE RPM EM IRAM)
// ============================================================================
void IRAM_ATTR onRcPinChange() {
  uint32_t now = micros();
  if (digitalRead(PIN_RC_INPUT) == HIGH) {
    rcRiseTime = now;
  } else {
    uint32_t width = now - rcRiseTime;
    if (width >= 850 && width <= 2150) {
      rcPulseWidthUs = (uint16_t)width;
      rcLastValidMs = millis();
    }
  }
}

void IRAM_ATTR onRpmPulse() {
  uint32_t nowUs = micros();
  uint32_t dtUs = nowUs - rpmLastEdgeUs;
  if (dtUs >= RPM_MIN_PULSE_US) {
    rpmLastEdgeUs = nowUs;
    portENTER_CRITICAL_ISR(&rpmMux);
    rpmPulseCounter++;
    portEXIT_CRITICAL_ISR(&rpmMux);
  }
}

// ============================================================================
// 5. HARDWARE: RPM POR INTERRUPÇÃO, ADC1, PWM BOMBA/STARTER
// ============================================================================
void setupRpmInterrupt() {
  // GPIO 34 é input-only e não possui pull-up/pull-down interno no ESP32;
  // certifique-se de ter resistor externo no condicionador do sensor ótico.
  pinMode(PIN_RPM_SENSOR, INPUT);
  attachInterrupt(digitalPinToInterrupt(PIN_RPM_SENSOR), onRpmPulse, RISING);
}

void setupAnalogInputs() {
  analogReadResolution(12); // 0 - 4095 no ADC1
  analogSetPinAttenuation(PIN_EGT_ADC, ADC_11db);
  analogSetPinAttenuation(PIN_VBAT_ADC, ADC_11db);
}

float readAnalogEgtCelsius() {
  // Média de 8 leituras em mV no ADC1 para reduzir ruído de bancada
  uint32_t sumMv = 0;
  const uint8_t samples = 8;
  for (uint8_t i = 0; i < samples; i++) {
    sumMv += analogReadMilliVolts(PIN_EGT_ADC);
  }
  float mv = (float)sumMv / (float)samples;
  float ratio = (mv - EGT_ADC_MIN_MV) / (EGT_ADC_MAX_MV - EGT_ADC_MIN_MV);
  ratio = constrain(ratio, 0.0f, 1.0f);
  return EGT_TEMP_MIN_C + ratio * (EGT_TEMP_MAX_C - EGT_TEMP_MIN_C);
}

void setPumpPwmPercent(float pct) {
  pct = constrain(pct, 0.0f, 100.0f);
  currentPumpPwm = pct;
  uint32_t maxDuty = (1 << LEDC_RES_PUMP) - 1;
  uint32_t duty = (uint32_t)((pct / 100.0f) * maxDuty);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWriteChannel(LEDC_CH_PUMP, duty);
#else
  ledcWrite(LEDC_CH_PUMP, duty);
#endif
}

void setStarterServoUs(uint16_t pulseUs) {
  pulseUs = constrain(pulseUs, 1000, 2000);
  uint32_t duty = (uint32_t)(((float)pulseUs / 20000.0f) * 65535.0f);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWriteChannel(LEDC_CH_STARTER, duty);
#else
  ledcWrite(LEDC_CH_STARTER, duty);
#endif
}

void setStarterPercent(float pct) {
  pct = constrain(pct, 0.0f, 100.0f);
  uint16_t us = 1000 + (uint16_t)(pct * 10.0f);
  setStarterServoUs(us);
}

float readBatteryVoltage() {
  float vPin = analogReadMilliVolts(PIN_VBAT_ADC) / 1000.0f;
  return vPin * 4.03f;
}

uint8_t calcLipoPercent(float vbat) {
  float pct = ((vbat - 9.9f) / (12.6f - 9.9f)) * 100.0f;
  return (uint8_t)constrain(pct, 0.0f, 100.0f);
}

// ============================================================================
// 6. PERSISTÊNCIA NVS (PREFERENCES)
// ============================================================================
void loadConfigNvs() {
  prefs.begin("kj66_fadec", true);
  cfg.pumpStartPwm = prefs.getFloat("pumpStart", 18.0f);
  cfg.idleRpmK     = prefs.getFloat("idleRpmK",  33.0f);
  cfg.maxRpmK      = prefs.getFloat("maxRpmK",  140.0f); // Ajustado para até 140k RPM
  cfg.egtMaxCutoff = prefs.getFloat("egtMax",   830.0f);
  cfg.rampUpRate   = prefs.getFloat("rampUp",     4.2f);
  cfg.rampDownRate = prefs.getFloat("rampDown",   3.5f);
  prefs.end();
}

void saveConfigNvs() {
  prefs.begin("kj66_fadec", false);
  prefs.putFloat("pumpStart", cfg.pumpStartPwm);
  prefs.putFloat("idleRpmK",  cfg.idleRpmK);
  prefs.putFloat("maxRpmK",   cfg.maxRpmK);
  prefs.putFloat("egtMax",    cfg.egtMaxCutoff);
  prefs.putFloat("rampUp",    cfg.rampUpRate);
  prefs.putFloat("rampDown",  cfg.rampDownRate);
  prefs.end();
}

// ============================================================================
// 7. MÁQUINA DE ESTADOS DA TURBINA KJ66 (CORE 1 - TEMPO REAL)
// ============================================================================
const char* stateToString(FadecState st) {
  switch (st) {
    case STATE_OFF:      return "OFF";
    case STATE_PREHEAT:  return "PREHEAT";
    case STATE_IGNITION: return "IGNITION";
    case STATE_RAMPUP:   return "RAMPUP";
    case STATE_RUNNING:  return "RUNNING";
    case STATE_COOLING:  return "COOLING";
    case STATE_ERROR:    return "ERROR";
    default:             return "OFF";
  }
}

void enterFaultState(const char* reason) {
  currentState = STATE_ERROR;
  stateEnterMs = millis();
  strncpy(activeFault, reason, sizeof(activeFault) - 1);
  activeFault[sizeof(activeFault) - 1] = '\0';
  setPumpPwmPercent(0.0f);
  digitalWrite(PIN_GAS_VALVE, LOW);
  digitalWrite(PIN_GLOW_PLUG, LOW);
}

void transitionTo(FadecState nextState) {
  currentState = nextState;
  stateEnterMs = millis();
  if (nextState != STATE_ERROR) {
    activeFault[0] = '\0';
  }
}

void runFadecStateMachine(float dt, float radioPct, bool rcSignalValid) {
  uint32_t elapsedInState = millis() - stateEnterMs;
  bool starterActive = false;
  bool glowActive = false;
  bool gasActive = false;

  if (currentEgt >= cfg.egtMaxCutoff &&
      currentState != STATE_OFF &&
      currentState != STATE_COOLING &&
      currentState != STATE_ERROR) {
    enterFaultState("OVERTEMP CUTOFF (EGT MAX)");
  }

  if (!rcSignalValid &&
      (currentState == STATE_PREHEAT || currentState == STATE_IGNITION ||
       currentState == STATE_RAMPUP  || currentState == STATE_RUNNING)) {
    enterFaultState("RC SIGNAL LOST (FAILSAFE)");
  }

  switch (currentState) {
    case STATE_OFF: {
      setPumpPwmPercent(0.0f);
      setStarterPercent(0.0f);
      digitalWrite(PIN_GLOW_PLUG, LOW);
      digitalWrite(PIN_GAS_VALVE, LOW);
      piIntegral = 0.0f;
      static uint32_t highStickStart = 0;
      if (rcSignalValid && radioPct > 85.0f && currentEgt < 100.0f) {
        if (highStickStart == 0) highStickStart = millis();
        if (millis() - highStickStart > 1500) {
          highStickStart = 0;
          transitionTo(STATE_PREHEAT);
        }
      } else {
        highStickStart = 0;
      }
      break;
    }
    case STATE_PREHEAT: {
      starterActive = true;
      glowActive = true;
      gasActive = false;
      setPumpPwmPercent(0.0f);
      setStarterPercent(35.0f);
      digitalWrite(PIN_GLOW_PLUG, HIGH);
      digitalWrite(PIN_GAS_VALVE, LOW);
      if (elapsedInState >= 2500) {
        transitionTo(STATE_IGNITION);
      }
      break;
    }
    case STATE_IGNITION: {
      starterActive = true;
      glowActive = true;
      gasActive = true;
      setPumpPwmPercent(0.0f);
      setStarterPercent(40.0f);
      digitalWrite(PIN_GLOW_PLUG, HIGH);
      digitalWrite(PIN_GAS_VALVE, HIGH);
      if (currentEgt >= 105.0f) {
        setPumpPwmPercent(cfg.pumpStartPwm);
        transitionTo(STATE_RAMPUP);
      } else if (elapsedInState > 7000) {
        enterFaultState("IGNITION TIMEOUT (NO FLAME)");
      }
      break;
    }
    case STATE_RAMPUP: {
      bool needStarter = (currentRpm < 25000);
      bool needGlow    = (currentRpm < 18000);
      bool needGas     = (currentRpm < 15000);
      starterActive = needStarter;
      glowActive    = needGlow;
      gasActive     = needGas;
      setStarterPercent(needStarter ? 65.0f : 0.0f);
      digitalWrite(PIN_GLOW_PLUG, needGlow ? HIGH : LOW);
      digitalWrite(PIN_GAS_VALVE, needGas ? HIGH : LOW);
      float targetIdlePwm = 26.0f;
      float nextPwm = currentPumpPwm + (cfg.rampUpRate * 0.85f) * dt;
      if (nextPwm > targetIdlePwm) nextPwm = targetIdlePwm;
      setPumpPwmPercent(nextPwm);
      if (currentRpm >= (uint32_t)(cfg.idleRpmK * 1000.0f)) {
        setStarterPercent(0.0f);
        digitalWrite(PIN_GLOW_PLUG, LOW);
        digitalWrite(PIN_GAS_VALVE, LOW);
        transitionTo(STATE_RUNNING);
      } else if (elapsedInState > 25000) {
        enterFaultState("RAMPUP TIMEOUT (SPOOL FAIL)");
      }
      break;
    }
    case STATE_RUNNING: {
      digitalWrite(PIN_GLOW_PLUG, LOW);
      digitalWrite(PIN_GAS_VALVE, LOW);
      setStarterPercent(0.0f);
      static uint32_t lowStickStart = 0;
      if (radioPct <= 2.0f) {
        if (lowStickStart == 0) lowStickStart = millis();
        if (millis() - lowStickStart > 1200) {
          lowStickStart = 0;
          transitionTo(STATE_COOLING);
          break;
        }
      } else {
        lowStickStart = 0;
      }
      if (currentEgt < 260.0f && elapsedInState > 3000) {
        enterFaultState("FLAMEOUT DETECTED (EGT DROP)");
        break;
      }
      float minRpm = cfg.idleRpmK * 1000.0f;
      float maxRpm = cfg.maxRpmK * 1000.0f;
      float setpointRpm = minRpm + (radioPct / 100.0f) * (maxRpm - minRpm);
      float feedforwardPwm = 26.0f + (radioPct / 100.0f) * 66.0f;
      float rpmError = setpointRpm - (float)currentRpm;
      piIntegral = constrain(piIntegral + rpmError * dt * 0.00015f, -8.0f, 8.0f);
      float desiredPwm = constrain(feedforwardPwm + (rpmError * 0.0004f) + piIntegral, 22.0f, 98.0f);
      float airFactor = (currentRpm < 60000) ? 0.75f : 1.25f;
      float nextPwm = currentPumpPwm;
      if (desiredPwm > currentPumpPwm) {
        nextPwm = min(desiredPwm, currentPumpPwm + (cfg.rampUpRate * airFactor) * dt);
      } else {
        nextPwm = max(desiredPwm, currentPumpPwm - cfg.rampDownRate * dt);
      }
      setPumpPwmPercent(nextPwm);
      break;
    }
    case STATE_COOLING: {
      setPumpPwmPercent(0.0f);
      digitalWrite(PIN_GLOW_PLUG, LOW);
      digitalWrite(PIN_GAS_VALVE, LOW);
      if (currentEgt > 95.0f) {
        starterActive = true;
        setStarterPercent(30.0f);
      } else {
        starterActive = false;
        setStarterPercent(0.0f);
        if (currentRpm < 500) {
          transitionTo(STATE_OFF);
        }
      }
      break;
    }
    case STATE_ERROR: {
      setPumpPwmPercent(0.0f);
      digitalWrite(PIN_GLOW_PLUG, LOW);
      digitalWrite(PIN_GAS_VALVE, LOW);
      if (currentEgt > 100.0f) {
        starterActive = true;
        setStarterPercent(30.0f);
      } else {
        starterActive = false;
        setStarterPercent(0.0f);
      }
      if (rcSignalValid && radioPct <= 2.0f && currentEgt <= 95.0f && elapsedInState > 3000) {
        transitionTo(STATE_OFF);
      }
      break;
    }
  }

  if (xSemaphoreTake(telemetryMutex, 0) == pdTRUE) {
    sharedTelemetry.rpm        = currentRpm;
    sharedTelemetry.egt        = currentEgt;
    sharedTelemetry.vbat       = currentVbat;
    sharedTelemetry.battPct    = calcLipoPercent(currentVbat);
    sharedTelemetry.radioPct   = radioPct;
    sharedTelemetry.rcPulseUs  = rcPulseWidthUs;
    sharedTelemetry.pumpPwm    = currentPumpPwm;
    sharedTelemetry.state      = currentState;
    sharedTelemetry.starterOn  = starterActive;
    sharedTelemetry.glowOn     = glowActive;
    sharedTelemetry.gasOn      = gasActive;
    strncpy(sharedTelemetry.faultReason, activeFault, sizeof(sharedTelemetry.faultReason));
    xSemaphoreGive(telemetryMutex);
  }
}

// ============================================================================
// 8. ATUALIZAÇÃO DO DISPLAY OLED 0.96" (I2C - CORE 1)
// ============================================================================
void updateOledDisplay() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("KJ66:");
  display.print(stateToString(currentState));
  display.setCursor(86, 0);
  display.print("AP:");
  display.print(ws.count());
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.setCursor(0, 14);
  display.print("RPM:");
  display.setTextSize(2);
  display.setCursor(30, 13);
  display.print(currentRpm / 1000.0f, 1);
  display.setTextSize(1);
  display.print("k");
  display.setCursor(0, 34);
  display.print("EGT:");
  display.setTextSize(2);
  display.setCursor(30, 32);
  display.print((int)currentEgt);
  display.setTextSize(1);
  display.print(" C");
  display.drawLine(0, 51, 127, 51, SSD1306_WHITE);
  display.setCursor(0, 55);
  display.print("PWM:");
  display.print((int)currentPumpPwm);
  display.print("% ");
  display.print("BAT:");
  display.print(currentVbat, 1);
  display.print("V");
  display.display();
}

// ============================================================================
// 9. CORE 0: WI-FI AP + SERVIDOR PASSIVO + ENVIO A CADA 200 MS (5 Hz)
// ============================================================================
void onWsEvent(AsyncWebSocket* serverPtr, AsyncWebSocketClient* client,
               AwsEventType type, void* arg, uint8_t* data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    Serial.printf("[Core 0] Cliente WebSocket #%u conectado\n", client->id());
  } else if (type == WS_EVT_DISCONNECT) {
    Serial.printf("[Core 0] Cliente WebSocket #%u desconectado\n", client->id());
  } else if (type == WS_EVT_DATA) {
    if (WEB_PASSIVE_ONLY) {
      return;
    }
  }
}

void wifiTelemetryTaskCore0(void* pvParameters) {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  IPAddress ip = WiFi.softAPIP();
  Serial.print("[Core 0] AP Iniciado. Acesse: http://");
  Serial.println(ip);
  ws.onEvent(onWsEvent);
  server.addHandler(&ws);
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    request->send_P(200, "text/html; charset=utf-8", INDEX_HTML);
  });
  server.begin();
  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t xPeriod = pdMS_TO_TICKS(200);
  char jsonBuffer[320];
  for (;;) {
    vTaskDelayUntil(&xLastWakeTime, xPeriod);
    ws.cleanupClients();
    if (ws.count() > 0) {
      TelemetrySnapshot snap;
      if (xSemaphoreTake(telemetryMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        snap = sharedTelemetry;
        xSemaphoreGive(telemetryMutex);
        snprintf(
          jsonBuffer, sizeof(jsonBuffer),
          "{\"rpm\":%lu,\"egt\":%.1f,\"vbat\":%.2f,\"batt\":%u,"
          "\"rc\":%.1f,\"rcUs\":%u,\"pwm\":%.1f,\"state\":\"%s\","
          "\"fault\":\"%s\",\"act\":{\"starter\":%s,\"glow\":%s,\"gas\":%s}}",
          (unsigned long)snap.rpm,
          snap.egt,
          snap.vbat,
          snap.battPct,
          snap.radioPct,
          snap.rcPulseUs,
          snap.pumpPwm,
          stateToString(snap.state),
          snap.faultReason,
          snap.starterOn ? "true" : "false",
          snap.glowOn    ? "true" : "false",
          snap.gasOn     ? "true" : "false"
        );
        ws.textAll(jsonBuffer);
      }
    }
  }
}

// ============================================================================
// 10. SETUP E LOOP PRINCIPAL (CORE 1 - TEMPO REAL 100 Hz)
// ============================================================================
void setup() {
  Serial.begin(115200);
  pinMode(PIN_GLOW_PLUG, OUTPUT);
  pinMode(PIN_GAS_VALVE, OUTPUT);
  digitalWrite(PIN_GLOW_PLUG, LOW);
  digitalWrite(PIN_GAS_VALVE, LOW);

#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttachChannel(PIN_PUMP_PWM, LEDC_FREQ_PUMP, LEDC_RES_PUMP, LEDC_CH_PUMP);
#else
  ledcSetup(LEDC_CH_PUMP, LEDC_FREQ_PUMP, LEDC_RES_PUMP);
  ledcAttachPin(PIN_PUMP_PWM, LEDC_CH_PUMP);
#endif
  setPumpPwmPercent(0.0f);

#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttachChannel(PIN_STARTER_PWM, LEDC_FREQ_STARTER, LEDC_RES_STARTER, LEDC_CH_STARTER);
#else
  ledcSetup(LEDC_CH_STARTER, LEDC_FREQ_STARTER, LEDC_RES_STARTER);
  ledcAttachPin(PIN_STARTER_PWM, LEDC_CH_STARTER);
#endif
  setStarterPercent(0.0f);

  pinMode(PIN_RC_INPUT, INPUT);
  attachInterrupt(digitalPinToInterrupt(PIN_RC_INPUT), onRcPinChange, CHANGE);

  setupAnalogInputs();
  setupRpmInterrupt();
  loadConfigNvs();

  currentEgt = readAnalogEgtCelsius();

  Wire.begin(OLED_SDA, OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("[AVISO] OLED SSD1306 nao encontrado no barramento I2C.");
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(10, 24);
    display.println("KJ66 FADEC v1.3");
    display.setCursor(10, 38);
    display.println("Iniciando sistemas...");
    display.display();
  }

  telemetryMutex = xSemaphoreCreateMutex();

  xTaskCreatePinnedToCore(
    wifiTelemetryTaskCore0,
    "WiFiTelemetryCore0",
    6144,
    NULL,
    1,
    NULL,
    0
  );
}

void loop() {
  static uint32_t lastControlMs = 0;
  static uint32_t lastRpmCalcUs = 0;
  static uint32_t lastEgtReadMs = 0;
  static uint32_t lastOledMs    = 0;

  uint32_t nowMs = millis();
  uint32_t nowUs = micros();

  // 1. Cálculo de RPM via interrupção externa a cada 50 ms (20 Hz)
  // Usando micros() na janela de cálculo para máxima precisão até 140k RPM (2 pulsos/volta)
  if (nowUs - lastRpmCalcUs >= 50000UL) {
    uint32_t dtUs = nowUs - lastRpmCalcUs;
    lastRpmCalcUs = nowUs;

    uint32_t pulseCount = 0;
    portENTER_CRITICAL(&rpmMux);
    pulseCount = rpmPulseCounter;
    rpmPulseCounter = 0;
    portEXIT_CRITICAL(&rpmMux);

    // RPM = (pulsos / PULSES_PER_REV) * (60.000.000 us / dtUs)
    uint32_t instantRpm = (uint32_t)(((uint64_t)pulseCount * 60000000ULL) / ((uint64_t)PULSES_PER_REV * dtUs));
    if (instantRpm <= RPM_MAX_LIMIT) {
      currentRpm = (currentRpm * 3 + instantRpm) / 4;
    }
  }

  // 2. Leitura analógica de EGT (ADC1 - GPIO 33) e VBAT a cada 100 ms (10 Hz)
  if (nowMs - lastEgtReadMs >= 100) {
    lastEgtReadMs = nowMs;
    float tempC = readAnalogEgtCelsius();
    if (!isnan(tempC) && tempC > -10.0f && tempC < 1200.0f) {
      currentEgt = (currentEgt * 0.7f) + (tempC * 0.3f);
    }
    currentVbat = readBatteryVoltage();
  }

  // 3. Malha Determinística do FADEC a 100 Hz (a cada 10 ms) no Core 1
  if (nowMs - lastControlMs >= 10) {
    float dt = (nowMs - lastControlMs) / 1000.0f;
    lastControlMs = nowMs;
    bool rcValid = (nowMs - rcLastValidMs) < 250;
    float radioPct = 0.0f;
    if (rcValid) {
      radioPct = ((float)rcPulseWidthUs - 1000.0f) / 10.0f;
      radioPct = constrain(radioPct, 0.0f, 100.0f);
    }
    runFadecStateMachine(dt, radioPct, rcValid);
  }

  // 4. Atualização do OLED 0.96" a cada 100 ms (10 Hz)
  if (nowMs - lastOledMs >= 100) {
    lastOledMs = nowMs;
    updateOledDisplay();
  }
}