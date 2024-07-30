#ifndef CEJAS_H
#define CEJAS_H

#include "./Motor.h"

class Cejas {
private:
  Motor ceja_izq1;  //el de mas abajo
  Motor ceja_izq2;
  Motor ceja_der1;
  Motor ceja_der2;

  unsigned int cant_motores;

public:
  Cejas(Motor izq1, Motor izq2, Motor der1, Motor der2);

  Motor& getCeja_izq1();

  Motor& getCeja_izq2();

  Motor& getCeja_der1();

  Motor& getCeja_der2();

  Motor** getAllMotors();

  int getCantMotores();

};

#endif
