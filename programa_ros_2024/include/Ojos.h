#ifndef OJOS_H
#define OJOS_H

#include "./Motor.h"

class Ojos {
private:
  Motor iris_izq;
  Motor iris_der;
  Motor parpado_izq;
  Motor parpado_der;

  unsigned int cant_motores;

public:
  Ojos(Motor ir_izq, Motor ir_der, Motor par_izq, Motor par_der);

  Motor& getIris_izq();

  Motor& getIris_der();

  Motor& getParpado_izq();

  Motor& getParpado_der();

  float* getPosActuales();

  float* getLimIris();

  Motor** getAllMotors();

  int getCantMotores();

  float getLimMinIris();
};

#endif
