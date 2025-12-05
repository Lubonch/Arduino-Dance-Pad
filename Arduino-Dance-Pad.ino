#include "Keyboard.h"

const int PIN_ARRIBA = 2;
const int PIN_IZQ = 3;
const int PIN_ABAJO = 4;
const int PIN_DER = 5;
const int PIN_ARRIBADER = 6;
const int PIN_ARRIBAIZQ = 7;
const int PIN_ABAJODER = 8;
const int PIN_ABAJOIZQ = 9;
const int PIN_CENTRO = 10;

const char TECLA_ARRIBA = 's';
const char TECLA_IZQ = 'd';
const char TECLA_ABAJO = 'f';
const char TECLA_DER = 'g';
const char TECLA_ARRIBADER = 'h';
const char TECLA_ARRIBAIZQ = 'j';
const char TECLA_ABAJOIZQ = 'k';
const char TECLA_ABAJODER = 'l';
const char TECLA_CENTRO = 'm';

const int DEBOUNCE = 15; 

struct Flecha {
  int pin;
  char tecla;
  bool activa;
  unsigned long tiempoUltimoRebote;
};

Flecha flechas[9] = {
  {PIN_ARRIBA, TECLA_ARRIBA, false, 0},
  {PIN_IZQ, TECLA_IZQ, false, 0},
  {PIN_ABAJO, TECLA_ABAJO, false, 0},
  {PIN_DER, TECLA_DER, false, 0},
  {PIN_ARRIBADER, TECLA_ARRIBADER, false, 0},
  {PIN_ARRIBAIZQ, TECLA_ARRIBAIZQ, false, 0},
  {PIN_ABAJODER, TECLA_ABAJODER, false, 0},
  {PIN_ABAJOIZQ, TECLA_ABAJOIZQ, false, 0},
  {PIN_CENTRO, TECLA_CENTRO, false, 0}
};

void setup() {
  // INPUT_PULLUP es vital para este esquema de cableado
  for (int i = 0; i < 9; i++) {
    pinMode(flechas[i].pin, INPUT_PULLUP);
  }
  Keyboard.begin();
}

void loop() {
  for (int i = 0; i < 9; i++) {
    int lectura = digitalRead(flechas[i].pin);

    if (lectura == LOW && !flechas[i].activa) {
       if ((millis() - flechas[i].tiempoUltimoRebote) > DEBOUNCE) {
         Keyboard.press(flechas[i].tecla);
         flechas[i].activa = true;
         flechas[i].tiempoUltimoRebote = millis();
       }
    }
    else if (lectura == HIGH && flechas[i].activa) {
       if ((millis() - flechas[i].tiempoUltimoRebote) > DEBOUNCE) {
         Keyboard.release(flechas[i].tecla);
         flechas[i].activa = false;
         flechas[i].tiempoUltimoRebote = millis();
       }
    }
  }
}