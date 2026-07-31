/*
Equipe SESI Brotas - Robrótica

João Pedro Martinho - Mentor 
Moises - Tecnico
Miguel Denisovas - Programador
Lukas Alves Gonçalves - Construtor
Anna Clara Rodrigues Rebecca - Gestão, Organização e design
Heloisa Susi - Design, Parte artistica
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ====================
// OLED
// ====================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1);

// ====================
// ESTADO DO OLHO
// ====================

bool ligado = false;
bool displaysLigados = false;

bool inicioAnimacao = false;

unsigned long tempoInicio = 0;

unsigned long ultimoTempoPiscada = 0;
unsigned long intervaloPiscada = 4000;

unsigned long ultimoTempoOlhar = 0;
unsigned long intervaloOlhar = 2000;

bool piscando = false;

float progresso = 0.0;

int direcao = 1;
int piscadasRestantes = 0;

int alvoOlhoX = 0;
float olhoX = 0;

int alvoOlhoY = 0;
float olhoY = 0;

// ====================
// ULTRASSÔNICOS
// ====================

const int trigPin1 = 22;
const int echoPin1 = 23;

const int trigPin2 = 24;
const int echoPin2 = 25;

// ====================
// MOTOR EV3 DA TAMPA
// ====================

// MOTOR ESQUERDO
const int ENA = 5;
const int IN1 = 6;
const int IN2 = 7;

// MOTOR DIREITO
const int ENB = 10;
const int IN3 = 9;
const int IN4 = 8;

// ====================
// LEDS AZUIS
// ====================

const int ledAzul1 = A0;
const int ledAzul2 = A1;
const int ledAzul3 = A2;
const int ledAzul4 = A3;

// ====================
// LEDS VERMELHOS
// ====================

const int ledVerm1 = 28;
const int ledVerm2 = 29;
const int ledVerm3 = 30;
const int ledVerm4 = 31;

// ====================
// AJUSTES
// ====================

const int distanciaAbrir = 25;
const int distanciaLed = 20;

// tempo tampa
int tempoAbrirTampa = 550;
int tempoFecharTampa = 500;

// ====================
// ESTADOS
// ====================

bool tampaAberta = false;
bool bloqueioLeitura = false;

bool ledsAzuisLigados = false;
bool bloqueioSensorLed = false;

// ====================
// FUNÇÕES
// ====================

float easeInOut(float t) {

  return t * t * (3 - 2 * t);
}

// ====================
// DISTÂNCIA
// ====================

long medirDistancia(
  int trigPin,
  int echoPin) {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duracao =
    pulseIn(echoPin, HIGH, 30000);

  if (duracao == 0) {

    return 999;
  }

  long distancia =
    duracao * 0.0335 / 2;

  return distancia;
}

// ====================
// PARAR MOTOR
// ====================

void pararMotores() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// ====================
// ABRIR TAMPA
// ====================

void abrirTampa() {

  // liga leds vermelhos
  digitalWrite(ledVerm1, LOW);
  digitalWrite(ledVerm2, LOW);
  digitalWrite(ledVerm3, LOW);
  digitalWrite(ledVerm4, LOW);

  // motor frente
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 180);
  analogWrite(ENB, 180);

  delay(tempoAbrirTampa);

  pararMotores();
}

// ====================
// FECHAR TAMPA
// ====================

void fecharTampa() {

  // motor ré
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, 180);
  analogWrite(ENB, 180);

  delay(tempoFecharTampa);

  pararMotores();

  // apaga leds vermelhos
  digitalWrite(ledVerm1, HIGH);
  digitalWrite(ledVerm2, HIGH);
  digitalWrite(ledVerm3, HIGH);
  digitalWrite(ledVerm4, HIGH);
}

// ====================
// DESENHAR OLHO
// ====================

void desenharOlhoAnimado(float t) {

  display.clearDisplay();

  float e = easeInOut(t);

  int altura = 44 - (e * 40);

  if (altura < 4) {

    altura = 4;
  }

  // olho
  display.drawRoundRect(
    20,
    32 - altura / 2,
    88,
    altura,
    20,
    SSD1306_WHITE);

  // pupila
  if (altura > 10) {

    int tamanhoPupila =
      10 - (e * 8);

    if (tamanhoPupila < 2) {

      tamanhoPupila = 2;
    }

    display.fillCircle(
      64 + (int)olhoX,
      32 + (int)olhoY,
      tamanhoPupila,
      SSD1306_WHITE);
  }

  // sobrancelha
  int sobrancelhaY =
    5 + (e * 3);

  display.drawLine(
    40,
    sobrancelhaY,
    88,
    sobrancelhaY + (int)olhoX / 4,
    SSD1306_WHITE);

  display.display();
}

// ====================
// SETUP
// ====================

void setup() {

  Wire.begin();

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        0x3C)) {

    for (;;)
      ;
  }

  display.clearDisplay();
  display.display();

  // ultrassônicos
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);

  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);

  // motores EV3
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // leds azuis
  pinMode(ledAzul1, OUTPUT);
  pinMode(ledAzul2, OUTPUT);
  pinMode(ledAzul3, OUTPUT);
  pinMode(ledAzul4, OUTPUT);

  // leds vermelhos
  pinMode(ledVerm1, OUTPUT);
  pinMode(ledVerm2, OUTPUT);
  pinMode(ledVerm3, OUTPUT);
  pinMode(ledVerm4, OUTPUT);

  // estado inicial
  digitalWrite(ledAzul1, LOW);
  digitalWrite(ledAzul2, LOW);
  digitalWrite(ledAzul3, LOW);
  digitalWrite(ledAzul4, LOW);

  digitalWrite(ledVerm1, HIGH);
  digitalWrite(ledVerm2, HIGH);
  digitalWrite(ledVerm3, HIGH);
  digitalWrite(ledVerm4, HIGH);

  Serial.begin(9600);

  randomSeed(analogRead(A5));
}

// ====================
// LOOP
// ====================

void loop() {

  // ====================
  // COMANDOS SERIAL
  // ====================

  if (Serial.available()) {

    char comando = Serial.read();

    // Palma da mão
    if (comando == 'J') {

      abrirTampa();
    }

    // Cor detectada
    if (comando == 'B') {

      ledsAzuisLigados = true;

      if (!displaysLigados) {

        displaysLigados = true;

        ligado = true;

        inicioAnimacao = true;

        tempoInicio = millis();
      }
    }

    // Outro gesto
    if (comando == 'D') {

      display.clearDisplay();

      display.setTextSize(2);
      display.setTextColor(SSD1306_WHITE);

      display.setCursor(10, 25);
      display.println("OLA!");

      display.display();
    }
  }

  unsigned long tempoAtual =
    millis();

  long distanciaTampa =
    medirDistancia(
      trigPin1,
      echoPin1);

  delay(20);

  long distanciaLeds =
    medirDistancia(
      trigPin2,
      echoPin2);

  delay(20);

  Serial.print("Tampa: ");
  Serial.print(distanciaTampa);

  Serial.print(" cm | LEDs: ");

  Serial.print(distanciaLeds);

  Serial.println(" cm");

  // ====================
  // SENSOR LEDS AZUIS
  // ====================

  if (
    distanciaLeds > 0 && distanciaLeds <= distanciaLed && !bloqueioSensorLed) {

    ledsAzuisLigados =
      !ledsAzuisLigados;

    bloqueioSensorLed = true;

    if (
      !displaysLigados) {

      displaysLigados = true;

      ligado = true;

      inicioAnimacao = true;

      tempoInicio = tempoAtual;
    }

    delay(500);
  }

  if (
    distanciaLeds > distanciaLed + 5) {

    bloqueioSensorLed = false;
  }

  // leds azuis
  if (ledsAzuisLigados) {

    digitalWrite(ledAzul1, HIGH);
    digitalWrite(ledAzul2, HIGH);
    digitalWrite(ledAzul3, HIGH);
    digitalWrite(ledAzul4, HIGH);

  } else {

    digitalWrite(ledAzul1, LOW);
    digitalWrite(ledAzul2, LOW);
    digitalWrite(ledAzul3, LOW);
    digitalWrite(ledAzul4, LOW);
  }

  // ====================
  // SENSOR TAMPA
  // ====================

  if (
    distanciaTampa > 0 && distanciaTampa <= distanciaAbrir && !bloqueioLeitura) {

    if (!tampaAberta) {

      abrirTampa();

      tampaAberta = true;

    } else {

      fecharTampa();

      tampaAberta = false;
    }

    bloqueioLeitura = true;

    delay(800);
  }

  if (
    distanciaTampa > distanciaAbrir + 5) {

    bloqueioLeitura = false;
  }

  // ====================
  // ANIMAÇÃO OLHO
  // ====================

  if (ligado) {

    if (inicioAnimacao) {

      unsigned long t =
        tempoAtual - tempoInicio;

      if (t < 3000) {

        alvoOlhoX = -30;

      } else if (t < 6000) {

        alvoOlhoX = 30;

      } else {

        inicioAnimacao = false;

        ultimoTempoOlhar =
          tempoAtual;
      }

      alvoOlhoY = 0;

    } else {

      if (
        tempoAtual - ultimoTempoOlhar > intervaloOlhar) {

        alvoOlhoX =
          random(-25, 26);

        alvoOlhoY =
          random(-5, 6);

        ultimoTempoOlhar =
          tempoAtual;

        intervaloOlhar =
          random(1500, 4000);
      }

      if (
        !piscando && tempoAtual - ultimoTempoPiscada > intervaloPiscada) {

        piscando = true;

        direcao = 1;

        progresso = 0.0;

        piscadasRestantes =
          (random(0, 100) < 30)
            ? 2
            : 1;

        ultimoTempoPiscada =
          tempoAtual;

        intervaloPiscada =
          random(3000, 7000);
      }
    }

    olhoX +=
      (alvoOlhoX - olhoX)
      * 0.05;

    olhoY +=
      (alvoOlhoY - olhoY)
      * 0.05;

    if (piscando) {

      float velocidade =
        (direcao == 1)
          ? 0.2
          : 0.08;

      progresso +=
        velocidade * direcao;

      if (progresso >= 1.0) {

        progresso = 1.0;

        direcao = -1;
      }

      if (progresso <= 0.0) {

        progresso = 0.0;

        piscadasRestantes--;

        if (
          piscadasRestantes > 0) {

          direcao = 1;

        } else {

          piscando = false;
        }
      }
    }

    desenharOlhoAnimado(progresso);

  } else {

    display.clearDisplay();
    display.display();
  }

  delay(20);
}