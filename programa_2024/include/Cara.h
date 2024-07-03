#include "./Ojos.h"
#include "./Cuello.h"
#include "./Cejas.h"

class Cara {
private:
  Ojos* ojos;
  Cuello* cuello;
  Cejas* cejas;
public:
  Cara(Ojos* oj, Cuello* cue, Cejas* cej);

  void raise_neck();

  void lift_neck();

  void raise_neck(int degree);

  void lift_neck(int degree);

  void raise_neck(int degree_left, int degree_right);

  void look_to(int degree);

  void look_to(int degree_left, int degree_right);

  void open_eyes();

  void close_eyes();

  void reset_motors();

  Motor** getAllMotors();

  Motor* getMotorByPin(int pin);

  void moveUntilEnd(float alpha);

  void move_motor(int pin, int degree);
};