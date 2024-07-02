#include <Servo.h>
#include <string.h>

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


unsigned long tiempoDeEspera;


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
  Motor(int pin_des, Servo* motor_des, int neutral, int min, int max) {
    pin = pin_des;
    motor = motor_des;
    neutralPosition = neutral;
    minPosition = min;
    maxPosition = max;
    actualPosition = neutral;
    lastPosition = actualPosition;
    desiredPosition = actualPosition;
  }

  Motor(const Motor& other) {
    pin = other.pin;
    motor = other.motor;
    neutralPosition = other.neutralPosition;
    minPosition = other.minPosition;
    maxPosition = other.maxPosition;
    actualPosition = other.actualPosition;
    lastPosition = other.lastPosition;
    desiredPosition = other.desiredPosition;
  }

  void setPin(int pin_des) {
    pin = pin_des;
  }
  void setNeutralPosition(float neutralPos) {
    neutralPosition = neutralPos;
  }
  void setActualPosition(float actualPos) {
    lastPosition = actualPosition;
    actualPosition = actualPos;
  }
  void setLastPosition(float lastPos) {
    lastPosition = lastPos;
  }
  void setDesiredPosition(float desiredPos) {
    desiredPosition = desiredPos;
  }
  void setMinPosition(int min) {
    minPosition = min;
  }
  void setMaxPosition(int max) {
    maxPosition = max;
  }
  void setMotor(Servo* motor_servo) {
    motor = motor_servo;
  }

  int getPin() {
    return pin;
  }
  int getNeutralPosition() {
    return neutralPosition;
  }
  int getMinPosition() {
    return minPosition;
  }
  int getMaxPosition() {
    return maxPosition;
  }
  Servo* getMotor() {
    return motor;
  }
  float getActualPosition() {
    return actualPosition;
  }
  float getLastPosition() {
    return lastPosition;
  }
  float getDesiredPosition() {
    return desiredPosition;
  }

  void moveToDegree(float grado) {

    if (!(grado < minPosition || grado > maxPosition)) {
      this->motor->write(int(grado));
      actualPosition = grado;
    } else {
      Serial.println("Te pasaste del valor!");
      Serial.print("Quiero: ");
      Serial.println(grado);
      Serial.print("Min: ");
      Serial.print(minPosition);
      Serial.print("Max: ");
      Serial.println(maxPosition);
      Serial.println("---------");
    }
    //PONER EXCEPCION
  }
};

class Cejas {
private:
  Motor ceja_izq1;  //el de mas abajo
  Motor ceja_izq2;
  Motor ceja_der1;
  Motor ceja_der2;

public:
  Cejas(Motor izq1, Motor izq2, Motor der1, Motor der2)
    : ceja_izq1(izq1), ceja_izq2(izq2), ceja_der1(der1), ceja_der2(der2) {
    ceja_izq1 = izq1;
    ceja_izq2 = izq2;
    ceja_der1 = der1;
    ceja_der2 = der2;
  }

  Motor& getCeja_izq1() {
    return ceja_izq1;
  }

  Motor& getCeja_izq2() {
    return ceja_izq2;
  }

  Motor& getCeja_der1() {
    return ceja_der1;
  }

  Motor& getCeja_der2() {
    return ceja_der2;
  }

  Motor* getAllMotors() {
    Motor* motores = new Motor[4]{ ceja_izq1, ceja_izq2, ceja_der1, ceja_der2 };
    return motores;
  }
};

class Cuello {
private:
  Motor cuello_izq;
  Motor cuello_der;
public:
  Cuello(Motor izq, Motor der)
    : cuello_izq(izq), cuello_der(der) {
    cuello_izq = izq;
    cuello_der = der;
  }

  Motor& getCuello_izq() {
    return cuello_izq;
  }

  Motor& getCuello_der() {
    return cuello_der;
  }

  Motor* getAllMotors() {
    Motor* motores = new Motor[2]{ cuello_izq, cuello_der };
    return motores;
  }

  void raise_neck() {
    int pos_der = cuello_der.getMinPosition();
    int pos_izq = cuello_izq.getMaxPosition();

    cuello_der.moveToDegree(pos_der);
    cuello_izq.moveToDegree(pos_izq);
  }

  void lift_neck() {
    int pos_der = cuello_der.getMaxPosition();
    int pos_izq = cuello_izq.getMinPosition();

    cuello_der.moveToDegree(pos_der);
    cuello_izq.moveToDegree(pos_izq);
  }

  void raise_neck(int degree) {
    int pos_der = cuello_der.getActualPosition();
    int pos_izq = cuello_izq.getActualPosition();

    pos_der -= degree;
    pos_izq += degree;
    cuello_der.moveToDegree(pos_der);
    cuello_izq.moveToDegree(pos_izq);
  }

  void lift_neck(int degree) {
    int pos_der = cuello_der.getActualPosition();
    int pos_izq = cuello_izq.getActualPosition();

    pos_der += degree;
    pos_izq -= degree;
    cuello_der.moveToDegree(pos_der);
    cuello_izq.moveToDegree(pos_izq);
  }

  void raise_neck(int degree_left, int degree_right) {
    cuello_der.moveToDegree(degree_left);
    cuello_izq.moveToDegree(degree_right);
  }
};

class Ojos {
private:
  Motor iris_izq;
  Motor iris_der;
  Motor parpado_izq;
  Motor parpado_der;

public:
  Ojos(Motor ir_izq, Motor ir_der, Motor par_izq, Motor par_der)
    : parpado_izq(par_izq), parpado_der(par_der), iris_izq(ir_izq), iris_der(ir_der) {
    iris_izq = ir_izq;
    iris_der = ir_der;
    parpado_izq = par_izq;
    parpado_der = par_der;
  }

  Motor& getIris_izq() {
    return iris_izq;
  }

  Motor& getIris_der() {
    return iris_der;
  }

  Motor& getParpado_izq() {
    return parpado_izq;
  }

  Motor& getParpado_der() {
    return parpado_der;
  }

  int* getPosActuales() {
    int pos[2];
    pos[0] = iris_izq.getActualPosition();
    pos[1] = iris_der.getActualPosition();
    return pos;
  }

  int* getLimIris() {
    int lim[2];
    lim[0] = iris_izq.getMinPosition();
    lim[1] = iris_der.getMaxPosition();
    return lim;
  }

  void open() {
    parpado_izq.moveToDegree(parpado_izq.getNeutralPosition());
    parpado_der.moveToDegree(parpado_der.getNeutralPosition());
  }

  void close() {
    parpado_izq.moveToDegree(parpado_izq.getMaxPosition());
    parpado_der.moveToDegree(parpado_der.getMinPosition());
  }

  void look_to(int degree) {
    iris_izq.moveToDegree(degree);
    iris_der.moveToDegree(degree);
  }

  void look_to(int degree_left, int degree_right) {
    iris_izq.moveToDegree(degree_left);
    iris_der.moveToDegree(degree_right);
  }
};


class Cara {
private:
  Ojos* ojos;
  Cuello* cuello;
  Cejas* cejas;
public:
  Cara(Ojos* oj, Cuello* cue, Cejas* cej)
    : ojos(oj), cuello(cue), cejas(cej) {
    ojos = oj;
    cuello = cue;
    cejas = cej;
  }

  void raise_neck() {
    Motor* cuello_der = &cuello->getCuello_der();
    Motor* cuello_izq = &cuello->getCuello_izq();

    cuello_der->setDesiredPosition(cuello_der->getMinPosition());
    cuello_izq->setDesiredPosition(cuello_izq->getMaxPosition());

    moveUntilEnd(0.05);
  }

  void lift_neck() {
    Motor* cuello_der = &cuello->getCuello_der();
    Motor* cuello_izq = &cuello->getCuello_izq();

    cuello_der->setDesiredPosition(cuello_der->getMaxPosition());
    cuello_izq->setDesiredPosition(cuello_izq->getMinPosition());

    moveUntilEnd(0.05);
  }

  void raise_neck(int degree) {
    Motor* cuello_der = &cuello->getCuello_der();
    Motor* cuello_izq = &cuello->getCuello_izq();

    cuello_der->setDesiredPosition(cuello_der->getActualPosition() - degree);
    cuello_izq->setDesiredPosition(cuello_izq->getActualPosition() + degree);

    moveUntilEnd(0.05);
  }

  void lift_neck(int degree) {
    Motor* cuello_der = &cuello->getCuello_der();
    Motor* cuello_izq = &cuello->getCuello_izq();

    cuello_der->setDesiredPosition(cuello_der->getActualPosition() + degree);
    cuello_izq->setDesiredPosition(cuello_izq->getActualPosition() - degree);

    moveUntilEnd(0.05);
  }

  void raise_neck(int degree_left, int degree_right) {

    cuello->getCuello_der().setDesiredPosition(degree_left);
    cuello->getCuello_izq().setDesiredPosition(degree_right);

    moveUntilEnd(0.03);
  }

  void look_to(int degree) {
    ojos->getIris_der().setDesiredPosition(degree);
    ojos->getIris_izq().setDesiredPosition(degree);

    moveUntilEnd(0.1);
  }

  void look_to(int degree_left, int degree_right) {
    ojos->getIris_izq().setDesiredPosition(degree_left);
    ojos->getIris_der().setDesiredPosition(degree_right);

    moveUntilEnd(0.05);
  }

  void open_eyes() {
    //ojos.open();
    ojos->getParpado_izq().setDesiredPosition(ojos->getParpado_izq().getNeutralPosition());
    ojos->getParpado_der().setDesiredPosition(ojos->getParpado_der().getNeutralPosition());


    moveUntilEnd(0.15);
  }

  void close_eyes() {
    ojos->getParpado_izq().setDesiredPosition(ojos->getParpado_izq().getMaxPosition());
    ojos->getParpado_der().setDesiredPosition(ojos->getParpado_der().getMinPosition());

    moveUntilEnd(0.15);
  }

  void reset_motors() {
    Motor** motores = getAllMotors();

    for (int i = 0; i < cant_motores; i++) {
      motores[i]->setDesiredPosition(motores[i]->getNeutralPosition());
    }


    moveUntilEnd(0.55);
    Serial.println("MOTORES RESETEADOS");
  }



  Motor** getAllMotors() {
    Motor* iris_der = &ojos->getIris_der();
    Motor* iris_izq = &ojos->getIris_izq();
    Motor* parpado_der = &ojos->getParpado_der();
    Motor* parpado_izq = &ojos->getParpado_izq();
    Motor* cuello_der = &cuello->getCuello_der();
    Motor* cuello_izq = &cuello->getCuello_izq();
    Motor* ceja_der1 = &cejas->getCeja_der1();
    Motor* ceja_der2 = &cejas->getCeja_der2();
    Motor* ceja_izq1 = &cejas->getCeja_izq1();
    Motor* ceja_izq2 = &cejas->getCeja_izq2();

    Motor** motores = new Motor* [10] {
      parpado_der, parpado_izq, iris_der, iris_izq, cuello_der, cuello_izq, ceja_der1, ceja_der2, ceja_izq1, ceja_izq2
    };

    return motores;
  }

  Motor* getMotorByPin(int pin) {
    Motor** motores = getAllMotors();

    bool found = false;
    int i = 0;

    Motor* motor = NULL;

    while (!found && i < cant_motores) {
      motor = motores[i];
      int pinActual = motor->getPin();
      found = pinActual == pin;
      i++;
    }

    return motor;
  }

  void moveUntilEnd(float alpha) {
    bool enPosObjetivo = true;
    do {
      enPosObjetivo = true;

      Motor** motores = getAllMotors();

      for (int i = 0; i < cant_motores; i++) {
        float actualPos = motores[i]->getActualPosition();
        float lastPos = motores[i]->getLastPosition();
        float desiredPos = motores[i]->getDesiredPosition();

        actualPos = ((desiredPos * alpha) + (lastPos * (1 - alpha)));

        // Serial.print(i);
        // Serial.print(": ");
        // Serial.print(desiredPos);
        // Serial.print(" * ");
        // Serial.print(alpha);
        // Serial.print(" + ");
        // Serial.print(lastPos);
        // Serial.print(" * ");
        // Serial.print(1-alpha);
        // Serial.print(" = ");
        // Serial.println(actualPos);
        //Serial.print(", ");
        //Serial.println(desiredPos);

        lastPos = actualPos;

        motores[i]->moveToDegree(actualPos);

        motores[i]->setActualPosition(actualPos);

        enPosObjetivo = enPosObjetivo && (abs(int(actualPos) - int(desiredPos)) <= 6);
      }

      //enPosObjetivo =false;
    } while (!(enPosObjetivo));
  }

  void move_motor(int pin, int degree) {
  }
};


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
}

void loop() {
  // cara.close_eyes();
  // delay(1000);
  // cara.open_eyes();
  // delay(1000);
  // cara.raise_neck();
  // delay(1000);
  // cara.lift_neck();
  // delay(1000);
  bool received_command = false;
  while (Serial.available() > 0) {
    int pin = Serial.readStringUntil(':').toInt();
    int posicion = Serial.readStringUntil(':').toInt();
    Serial.println(1);

    if (pin < MIN_PIN || pin > MAX_PIN) {
      Serial.println(pin);
      Serial.println("Pin invalido");
      return;
    } else {
      Serial.println(2);
      Motor* motor = cara.getMotorByPin(pin);
      int minPos = motor->getMinPosition();
      int maxPos = motor->getMaxPosition();
      Serial.println(3);
      if (posicion > minPos and posicion < maxPos) {
        motor->setDesiredPosition(posicion);
        Serial.println(4);
      } else
        motor->setDesiredPosition(motor->getNeutralPosition());
      received_command = true;
    }
  }
  if (received_command) {
    Serial.write('a');
    received_command = false;
    cara.moveUntilEnd(0.1);
  }
}
