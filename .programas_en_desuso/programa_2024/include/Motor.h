#ifndef MOTORES_H
#define MOTORES_H

#include <Servo.h>

class Motor {
private:
  int pin;
  Servo* motor;
  int neutralPosition;
  int minPosition;
  int maxPosition;
  float actualPosition;
  float lastPosition;
  float desiredPosition;

public:
  Motor(int pin_des, Servo* motor_des, int neutral, int min, int max);

  Motor(const Motor& other);

  void setPin(int pin_des);
  void setNeutralPosition(float neutralPos);
  void setActualPosition(float actualPos);
  void setLastPosition(float lastPos);
  void setDesiredPosition(float desiredPos);
  void setMinPosition(int min);
  void setMaxPosition(int max);
  void setMotor(Servo* motor_servo);

  int getPin();
  int getNeutralPosition();
  int getMinPosition();
  int getMaxPosition();
  Servo* getMotor();
  float getActualPosition();
  float getLastPosition();
  float getDesiredPosition();

  bool moveToDegree(float grado);
};

#endif