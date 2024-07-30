#ifndef CUELLO_H
#define CUELLO_H

#include "./Motor.h"

class Cuello {
private:
  Motor cuello_izq;
  Motor cuello_der;
  Motor cuello_abajo;

  unsigned int cant_motores;
public:
  Cuello(Motor izq, Motor der, Motor centro);

  Motor& getCuello_izq();

  Motor& getCuello_der();

  Motor& getCuello_abajo();

  Motor** getAllMotors();

  int getCantMotores();

  float* getPosActuales();

  float* getLimCuello();

  float* getNeutralPositionCuello();
};

#endif
