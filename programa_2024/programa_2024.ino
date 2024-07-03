#include <Servo.h>
#include <string.h>
#include "include/Motor.h"
#include "include/Cara.h"

Servo motor;

int pos = 90;

#define cant_motores 10
#define PRIMER_MOTOR 3

#define MIN_PIN 3
#define MAX_PIN 12

#define parpado_der_pin 3  //90
#define parpado_izq_pin 4  //90
#define iris_der_pin 5     //90
#define iris_izq_pin 6     //90
#define cuello_der_pin 7
#define cuello_izq_pin 8
#define ceja_der1_pin 9  //la de mas abajo
#define ceja_der2_pin 10
#define ceja_izq2_pin 12
#define ceja_izq1_pin 11  //la de mas abajo




Servo motores[cant_motores];

Motor parpado_der(parpado_der_pin, &motores[0], 90, 18, 90);
Motor parpado_izq(parpado_izq_pin, &motores[1], 80, 80, 150);
Motor iris_der(iris_der_pin, &motores[2], 90, 35, 145);
Motor iris_izq(iris_izq_pin, &motores[3], 90, 35, 145);
Motor cuello_der(cuello_der_pin, &motores[4], 90, 35, 145);
Motor cuello_izq(cuello_izq_pin, &motores[5], 90, 35, 145);
Motor ceja_der1(ceja_der1_pin, &motores[6], 90, 70, 100);
Motor ceja_der2(ceja_der2_pin, &motores[7], 90, 60, 100);
Motor ceja_izq1(ceja_izq1_pin, &motores[8], 90, 70, 100);
Motor ceja_izq2(ceja_izq2_pin, &motores[9], 90, 80, 120);



Ojos ojos(iris_izq, iris_der, parpado_izq, parpado_der);
Cuello cuello(cuello_izq, cuello_der);
Cejas cejas(ceja_izq1, ceja_izq2, ceja_der1, ceja_der2);

Cara cara(&ojos, &cuello, &cejas);

void setup() {
  Serial.begin(57600);


  for (int i = 0; i < cant_motores; i++) {
    motores[i].attach(i + PRIMER_MOTOR);
    delay(1000);
  }

  cara.reset_motors();
  Serial.println("MOTORES RESETEADOS");
}

void loop() {
  cara.close_eyes();
  delay(10);
  cara.open_eyes();
  delay(1000);
  cara.raise_neck();
  delay(1000);
  cara.lift_neck();
  delay(1000);
  // bool received_command = false;
  // while (Serial.available() > 0) {
  //   int pin = Serial.readStringUntil(':').toInt();
  //   int posicion = Serial.readStringUntil(':').toInt();
  //   Serial.println(1);

  //   if (pin < MIN_PIN || pin > MAX_PIN) {
  //     Serial.println(pin);
  //     Serial.println("Pin invalido");
  //     return;
  //   } else {
  //     Serial.println(2);
  //     Motor* motor = cara.getMotorByPin(pin);
  //     int minPos = motor->getMinPosition();
  //     int maxPos = motor->getMaxPosition();
  //     Serial.println(3);
  //     if (posicion > minPos and posicion < maxPos) {
  //       motor->setDesiredPosition(posicion);
  //       Serial.println(4);
  //     } else
  //       motor->setDesiredPosition(motor->getNeutralPosition());
  //     received_command = true;
  //   }
  // }
  // if (received_command) {
  //   Serial.write('a');
  //   received_command = false;
  //   cara.moveUntilEnd(0.1);
  // }
}
