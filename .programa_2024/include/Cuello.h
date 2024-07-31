#include "./Motor.h"

class Cuello {
private:
  Motor cuello_izq;
  Motor cuello_der;

  unsigned int cant_motores;
public:
  Cuello(Motor izq, Motor der);

  Motor& getCuello_izq();

  Motor& getCuello_der();

  Motor** getAllMotors();

  int getCantMotores();
};