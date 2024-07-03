#include "./Motor.h"

class Cuello {
private:
  Motor cuello_izq;
  Motor cuello_der;
public:
  Cuello(Motor izq, Motor der);

  Motor& getCuello_izq();

  Motor& getCuello_der();

  Motor* getAllMotors();
};