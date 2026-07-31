#include <Arduino.h>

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

const int trigPin1 = 11;
const int echoPin1 = 12;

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

const int ledAzul1 = 22;
const int ledAzul2 = 23;
const int ledAzul3 = 24;
const int ledAzul4 = 25;

// ====================
// LEDS VERMELHOS
// ====================

const int ledVerm1 = 26;
const int ledVerm2 = 27;
const int ledVerm3 = 28;
const int ledVerm4 = 29;

// ====================
// ESTADOS
// ====================

bool ledsAzuisLigados = false;

bool piscarLeds = false;

unsigned long tempoInicioPiscar = 0;
unsigned long ultimoPisca = 0;

const int tempoPiscando = 3000; // Pisca por 3 segundos
const int intervaloPisca = 200; // Troca a cada 200ms

bool estadoLeds = false;
// ====================
// FUNÇÕES
// ====================

float easeInOut(float t)
{

  return t * t * (3 - 2 * t);
}

// ====================
// AJUSTES
// ====================

const int distanciaDesligar = 25;

// tempo tampa
int tempoAbrirTampa = 600;
int tempoFecharTampa = 500;

// ====================
// DISTÂNCIA
// ====================

long medirDistancia(
    int trigPin,
    int echoPin)
{

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duracao =
      pulseIn(echoPin, HIGH, 30000);

  if (duracao == 0)
  {

    return 999;
  }

  long distancia =
      duracao * 0.0335 / 2;

  return distancia;
}

// ====================
// PARAR MOTOR
// ====================

void pararMotores()
{

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// ====================
// ABRIR TAMPA
// ====================

void abrirTampa()
{

  digitalWrite(ledVerm1, LOW);
  digitalWrite(ledVerm2, LOW);
  digitalWrite(ledVerm3, LOW);
  digitalWrite(ledVerm4, LOW);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 150);
  analogWrite(ENB, 150);

  delay(tempoAbrirTampa);

  pararMotores();
}

// ====================
// FECHAR TAMPA
// ====================

void fecharTampa()
{

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, 150);
  analogWrite(ENB, 150);

  delay(tempoFecharTampa);

  pararMotores();

  digitalWrite(ledVerm1, LOW);
  digitalWrite(ledVerm2, LOW);
  digitalWrite(ledVerm3, LOW);
  digitalWrite(ledVerm4, LOW);
}

// ====================
// DESENHAR OLHO
// ====================

void desenharOlhoAnimado(float t)
{

  display.clearDisplay();

  float e = easeInOut(t);

  int altura = 44 - (e * 40);

  if (altura < 4)
  {

    altura = 4;
  }

  display.drawRoundRect(
      20,
      32 - altura / 2,
      88,
      altura,
      20,
      SSD1306_WHITE);

  if (altura > 10)
  {

    int tamanhoPupila =
        10 - (e * 8);

    if (tamanhoPupila < 2)
    {

      tamanhoPupila = 2;
    }

    display.fillCircle(
        64 + (int)olhoX,
        32 + (int)olhoY,
        tamanhoPupila,
        SSD1306_WHITE);
  }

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

// ===================
// Desligar Tudo
// ===================

void desligarTudo()
{

  fecharTampa();
  pararMotores();

  digitalWrite(ledAzul1, LOW);
  digitalWrite(ledAzul2, LOW);
  digitalWrite(ledAzul3, LOW);
  digitalWrite(ledAzul4, LOW);

  digitalWrite(ledVerm1, LOW);
  digitalWrite(ledVerm2, LOW);
  digitalWrite(ledVerm3, LOW);
  digitalWrite(ledVerm4, LOW);

  display.clearDisplay();
  display.display();

  ligado = false;
  displaysLigados = false;
  ledsAzuisLigados = false;

  while (true)
  {
    delay(100);
  }
}

// ====================
// SETUP
// ====================

void setup()
{

  Wire.begin();

  if (!display.begin(
          SSD1306_SWITCHCAPVCC,
          0x3C))
  {

    for (;;)
      ;
  }

  display.clearDisplay();
  display.display();

  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ledAzul1, OUTPUT);
  pinMode(ledAzul2, OUTPUT);
  pinMode(ledAzul3, OUTPUT);
  pinMode(ledAzul4, OUTPUT);

  pinMode(ledVerm1, OUTPUT);
  pinMode(ledVerm2, OUTPUT);
  pinMode(ledVerm3, OUTPUT);
  pinMode(ledVerm4, OUTPUT);

  digitalWrite(ledAzul1, LOW);
  digitalWrite(ledAzul2, LOW);
  digitalWrite(ledAzul3, LOW);
  digitalWrite(ledAzul4, LOW);

  digitalWrite(ledVerm1, LOW);
  digitalWrite(ledVerm2, LOW);
  digitalWrite(ledVerm3, LOW);
  digitalWrite(ledVerm4, LOW);

  Serial.begin(9600);

  randomSeed(analogRead(A5));
}

// ====================
// LOOP
// ====================

void loop()
{

  if (Serial.available())
  {
    char comando = Serial.read();

    // ====================
    // B = COR AZUL
    // Liga LEDs azuis
    // ====================

    if (comando == 'B')
    {
      ledsAzuisLigados = true;
    }

    // ====================
    // b = Desliga LEDs azuis
    // ====================

    if (comando == 'b')
    {
      ledsAzuisLigados = false;
    }

    // ====================
    // J = MÃO ABERTA
    // Abre a tampa
    // ====================

    if (comando == 'J')
    {
      abrirTampa();
    }

    // ====================
    // D = SINAL DE PAZ
    // Liga display + LEDs vermelhos
    // ====================

    if (comando == 'D')
    {
      ligado = true;
      displaysLigados = true;
      inicioAnimacao = true;
      tempoInicio = millis();

      digitalWrite(ledVerm1, HIGH);
      digitalWrite(ledVerm2, HIGH);
      digitalWrite(ledVerm3, HIGH);
      digitalWrite(ledVerm4, HIGH);

      piscarLeds = true;
      tempoInicioPiscar = millis();
      ultimoPisca = millis();
    }

    // ====================
    // d = Desliga display
    // ====================

    if (comando == 'd')
    {
      ligado = false;
      displaysLigados = false;

      display.clearDisplay();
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

  // Serial.print("Tampa: ");
  // Serial.println(distanciaTampa);

  if (distanciaTampa > 5 && distanciaTampa <= distanciaDesligar)
  {
    Serial.println("OLHOS_OFF");
    delay(50); // Dá tempo para enviar pela Serial
    desligarTudo();
  }

  // ====================
  // LEDS AZUIS
  // ====================

  if (!piscarLeds)
  {
    if (ledsAzuisLigados)
    {
      digitalWrite(ledAzul1, HIGH);
      digitalWrite(ledAzul2, HIGH);
      digitalWrite(ledAzul3, HIGH);
      digitalWrite(ledAzul4, HIGH);
    }
    else
    {
      digitalWrite(ledAzul1, LOW);
      digitalWrite(ledAzul2, LOW);
      digitalWrite(ledAzul3, LOW);
      digitalWrite(ledAzul4, LOW);
    }
  }

  if (piscarLeds)
  {
    if (millis() - ultimoPisca >= intervaloPisca)
    {
      ultimoPisca = millis();
      estadoLeds = !estadoLeds;

      digitalWrite(ledAzul1, estadoLeds);
      digitalWrite(ledAzul2, estadoLeds);
      digitalWrite(ledAzul3, estadoLeds);
      digitalWrite(ledAzul4, estadoLeds);

      digitalWrite(ledVerm1, estadoLeds);
      digitalWrite(ledVerm2, estadoLeds);
      digitalWrite(ledVerm3, estadoLeds);
      digitalWrite(ledVerm4, estadoLeds);
    }

    if (millis() - tempoInicioPiscar >= tempoPiscando)
    {
      piscarLeds = false;

      digitalWrite(ledAzul1, LOW);
      digitalWrite(ledAzul2, LOW);
      digitalWrite(ledAzul3, LOW);
      digitalWrite(ledAzul4, LOW);

      digitalWrite(ledVerm1, LOW);
      digitalWrite(ledVerm2, LOW);
      digitalWrite(ledVerm3, LOW);
      digitalWrite(ledVerm4, LOW);
    }
  }

  // ====================
  // ANIMAÇÃO OLHO
  // ====================

  if (ligado)
  {

    if (inicioAnimacao)
    {

      unsigned long t =
          tempoAtual - tempoInicio;

      if (t < 3000)
      {

        alvoOlhoX = -30;
      }
      else if (t < 6000)
      {

        alvoOlhoX = 30;
      }
      else
      {

        inicioAnimacao = false;

        ultimoTempoOlhar =
            tempoAtual;
      }

      alvoOlhoY = 0;
    }
    else
    {

      if (
          tempoAtual - ultimoTempoOlhar > intervaloOlhar)
      {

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
          !piscando && tempoAtual - ultimoTempoPiscada > intervaloPiscada)
      {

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
        (alvoOlhoX - olhoX) * 0.05;

    olhoY +=
        (alvoOlhoY - olhoY) * 0.05;

    desenharOlhoAnimado(progresso);
  }
  else
  {

    display.clearDisplay();
    display.display();
  }

  delay(20);
}