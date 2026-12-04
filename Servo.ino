#include <Servo.h>
// --- Nossos 4 Servos ---
Servo baseServo;
Servo ombroServo;
Servo cotoveloServo;
Servo garraServo;

// --- Pinos---
int PIN_BASE = 2;
int PIN_OMBRO = 3;
int PIN_COTOVELO = 4;
int PIN_GARRA = 5;

// --- Setup (roda 1 vez) ---
void setup() {
  Serial.begin(9600);
  Serial.print("Calibracao de Servos \n");
  Serial.print("Envie os comandos:\n");
  Serial.print("b = base, o = ombro, c = cotovelo, g = garra\n");

  baseServo.attach(PIN_BASE);
  ombroServo.attach(PIN_OMBRO);
  cotoveloServo.attach(PIN_COTOVELO);
  garraServo.attach(PIN_GARRA);

// --- Posição inicial ---
  baseServo.write(90);
  ombroServo.write(90);
  cotoveloServo.write(90);
  garraServo.write(90);
}
// --- Movimento da Base ---
void movimento_base(float anguloRecebido){
  float anguloInicial = baseServo.read();
  float particao = (anguloRecebido - anguloInicial)/18; 
    for(int i = 0; i < 18; i++){
      baseServo.write(anguloInicial);
      anguloInicial = anguloInicial + particao;
      delay(20);
    } 
    baseServo.write(anguloRecebido);
  }
// --- Movimento do Ombro ---
void movimento_ombro(float anguloRecebido){
  float anguloInicial = ombroServo.read();
  float particao = (anguloRecebido - anguloInicial)/18; 
    for(int i = 0; i < 18; i++){
      ombroServo.write(anguloInicial);
      anguloInicial = anguloInicial + particao;
      delay(20);
    } 
    ombroServo.write(anguloRecebido);
  }
// --- Movimento do Cotovelo ---
void movimento_cotovelo(float anguloRecebido){
  float anguloInicial = cotoveloServo.read();
  float particao = (anguloRecebido - anguloInicial)/18; 
    for(int i = 0; i < 18; i++){
      cotoveloServo.write(anguloInicial);
      anguloInicial = anguloInicial + particao;
      delay(20);
    } 
    cotoveloServo.write(anguloRecebido);
  }
// --- Movimento da Garra---
void movimento_garra(float anguloRecebido){
  float anguloInicial = garraServo.read();
  float particao = (anguloRecebido - anguloInicial)/18; 
    for(int i = 0; i < 18; i++){
      garraServo.write(anguloInicial);
      anguloInicial = anguloInicial + particao;
      delay(20);
    } 
    garraServo.write(anguloRecebido);
    }

void loop() {
// --- Comandos da Torre de Hanoi ---

// --- Comunicação do Serial Monitor ---
// Verifica se tem algum dado na Serial
  if (Serial.available() > 0){
    // Le a letra do Serial
    char letra = Serial.read();
    float anguloRecebido = Serial.parseInt();
    switch (letra) {
          case 'b': // Base
            movimento_base(anguloRecebido);
            break;
          case 'o': // Ombro
            movimento_ombro(anguloRecebido);
            break;
          case 'c': // Cotovelo
            movimento_cotovelo(anguloRecebido);
            break;
          case 'g': // Garra
            movimento_garra(anguloRecebido);
            break;
        }
      } 
  while(Serial.available() > 0) {
        Serial.read();
  }
  }
