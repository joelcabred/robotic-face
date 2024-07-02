#include <Servo.h>

#define cantMotores    11
#define primerMotor    3
#define cantidad  6
#define TIEMPO_PESTANEO 4000

#define pestania_izq 4
#define pestania_der 3
#define ojo_izq 6
#define ojo_der 5
#define ceja_izq1 12 //la de mas abajo
#define ceja_izq2 11
#define ceja_der1 9 //la de mas abajo
#define ceja_der2 10
#define cuello_izq 8
#define cuello_der 7


int posicion;
int pin;
int Estado;

unsigned long tiempoDeEspera;
unsigned long ultimoPestaneo;

float porcentajeActual = 0.05;
float porcentajeAnterior = 0.95;

long tiempo;
long posicionAleatoria;

struct servoSuavizado {
  float posActual;
  float posAnterior;
  float posObjetivo;
  Servo motor;
};

float posicionesNeutras[] = {90, 90, 90, 90, 80, 90, 90, 90, 90, 90, 90};

servoSuavizado cuello[cantMotores];

void resetMotores() {
  for (int i = 0; i < cantMotores; i++) {
    cuello[i].posObjetivo = posicionesNeutras[i];
  }
}

void moverHastaTerminado(float porObjetivo, float porActual) {
  bool enPosicionObjetivo = true;
  do {
    enPosicionObjetivo = true;

    for (int i = 0; i < cantMotores; i++) {
      cuello[i].posActual = (cuello[i].posObjetivo * porObjetivo) + (cuello[i].posAnterior * porActual);
      cuello[i].posAnterior = cuello[i].posActual;
      cuello[i].motor.write(int(cuello[i].posActual));
      enPosicionObjetivo = enPosicionObjetivo && (abs(int(cuello[i].posActual) - int(cuello[i].posObjetivo)) < 3) ;
    }
    delay(10);
  } while ( !(enPosicionObjetivo));
}

void abrirOjos() {
  cuello[3 - primerMotor].posObjetivo = 65;
  cuello[4 - primerMotor].posObjetivo = 105;
  moverHastaTerminado(0.15, 0.85);
}

void cerrarOjos() {
  cuello[3 - primerMotor].posObjetivo = 12;
  cuello[4 - primerMotor].posObjetivo = 150;
  moverHastaTerminado(0.15, 0.85);
}

void mirar(int valor) {
  cuello[5 - primerMotor].posObjetivo = valor;
  moverHastaTerminado(0.1, 0.9);
}

void giroZ(float pGiro) {         //Negación
  cuello[8 - primerMotor].posObjetivo = pGiro;
  moverHastaTerminado(0.03, 0.97);
}

void tilt(float pGiro) {
  cuello[6 - primerMotor].posObjetivo = pGiro;
  cuello[7 - primerMotor].posObjetivo = pGiro;
  moverHastaTerminado(0.03, 0.97);
}

void levanteMirada(float pGiro) {
  cuello[7 - primerMotor].posObjetivo =  pGiro;
  cuello[6 - primerMotor].posObjetivo =  180 - pGiro;
  moverHastaTerminado(0.03, 0.97);
}

void irANeutro() {
  for (int i = 0; i < cantMotores; i++) {
    cuello[i].posObjetivo = 90;
    cuello[i].posAnterior = 90;
    cuello[i].posActual = 90;
  }
  moverHastaTerminado(0.1, 0.9);
}

void setup() {
  Serial.begin(115200);

  tiempo = random(1500, 3000);
  posicionAleatoria = 90;

  Estado = random(1, cantidad);

  for (int i = 0; i < cantMotores; i++) {
    cuello[i].motor.attach(i + primerMotor);
    cuello[i].posObjetivo = posicionesNeutras[i];
    cuello[i].posAnterior = posicionesNeutras[i];
    cuello[i].posActual = posicionesNeutras[i];
  }
  
    Serial.println("EMOCIONES");
    Serial.println("(1)Feliz");
    Serial.println("(2)Triste");
    Serial.println("(3)Aburrido");
  
  ultimoPestaneo = millis();
}

bool received_command = false;
void loop() {
/*  while (Serial.available() > 0) {
    pin = Serial.readStringUntil(':').toInt();
    posicion = Serial.readStringUntil(':').toInt();

    if (posicion > 0 and posicion < 180)
      cuello[pin - primerMotor].posObjetivo = posicion;
    else
      cuello[pin - primerMotor].posObjetivo = posicionesNeutras[pin - primerMotor];

    tiempoDeEspera = millis();
    received_command = true;

  }
  parpado_der,parpado_izq,
*/
  if (received_command) {
    tiempoDeEspera = millis();
    ultimoPestaneo = millis();
    Serial.write('a');
    received_command = false;
  }

  for (int i = 0; i < cantMotores; i++) {
    cuello[i].posActual = (cuello[i].posObjetivo * 0.05) + (cuello[i].posAnterior * 0.95);
    cuello[i].posAnterior = cuello[i].posActual;
    cuello[i].motor.write(int(cuello[i].posActual));
  }
  delay(10);

  if (millis() - ultimoPestaneo > TIEMPO_PESTANEO) {
    cerrarOjos();
    delay(50);
    abrirOjos();
    ultimoPestaneo = millis();
  }

  if (millis() - tiempoDeEspera > tiempo) {
    Estado = random(1, cantidad);
    resetMotores();
    switch (Estado) {
      case 1:
        cerrarOjos();
        delay(50);
        abrirOjos();
        break;
      case 2:
        posicionAleatoria = random(120, 150);
        levanteMirada(posicionAleatoria);
        tiempo = random(1000, 2000);
        delay(tiempo);
        posicionAleatoria = random(50, 80);
        levanteMirada(posicionAleatoria);
        tiempo = random(3000, 7000);
        delay(tiempo);
        levanteMirada(90);
        break;
      case 3:
        posicionAleatoria = random(20, 40);
        tilt(posicionAleatoria);
        tiempo = random(1000, 2000);
        delay(tiempo);
        posicionAleatoria = random(120, 150);
        tilt(posicionAleatoria);
        tiempo = random(1000, 2000);
        delay(tiempo);
        tilt(90);
        break;
      case 4:
        posicionAleatoria = random(130, 170);
        giroZ(posicionAleatoria);
        tiempo = random(1000, 2000);
        delay(tiempo);
        posicionAleatoria = random(30, 50);
        giroZ(posicionAleatoria);
        tiempo = random(1000, 2000);
        delay(tiempo);
        giroZ(90);
        break;
      case 5:
        posicionAleatoria = random(120, 150);
        mirar(posicionAleatoria);
        tiempo = random(1000, 2000);
        delay(tiempo);
        posicionAleatoria = random(30, 60);
        mirar(posicionAleatoria);
        tiempo = random(1000, 2000);
        delay(tiempo);
        mirar(90);
        break;
    }
    tiempoDeEspera = millis();
    tiempo = random(4000, 6000);
  }
}
