#include "../include/Cara.h"

Cara::Cara(Ojos* oj, Cuello* cue, Cejas* cej)
    : ojos(oj), cuello(cue), cejas(cej) {
    ojos = oj;
    cuello = cue;
    cejas = cej;
}

void Cara::raise_neck() {
    Motor* cuello_der = &cuello->getCuello_der();
    Motor* cuello_izq = &cuello->getCuello_izq();

    cuello_der->setDesiredPosition(cuello_der->getMinPosition());
    cuello_izq->setDesiredPosition(cuello_izq->getMaxPosition());

    moveUntilEnd(0.05);
}

void Cara::lift_neck() {
    Motor* cuello_der = &cuello->getCuello_der();
    Motor* cuello_izq = &cuello->getCuello_izq();

    cuello_der->setDesiredPosition(cuello_der->getMaxPosition());
    cuello_izq->setDesiredPosition(cuello_izq->getMinPosition());

    moveUntilEnd(0.05);
}

void Cara::raise_neck(int degree) {
    Motor* cuello_der = &cuello->getCuello_der();
    Motor* cuello_izq = &cuello->getCuello_izq();

    cuello_der->setDesiredPosition(cuello_der->getActualPosition() - degree);
    cuello_izq->setDesiredPosition(cuello_izq->getActualPosition() + degree);

    moveUntilEnd(0.05);
}

void Cara::lift_neck(int degree) {
    Motor* cuello_der = &cuello->getCuello_der();
    Motor* cuello_izq = &cuello->getCuello_izq();

    cuello_der->setDesiredPosition(cuello_der->getActualPosition() + degree);
    cuello_izq->setDesiredPosition(cuello_izq->getActualPosition() - degree);

    moveUntilEnd(0.05);
}

void Cara::raise_neck(int degree_left, int degree_right) {

    cuello->getCuello_der().setDesiredPosition(degree_left);
    cuello->getCuello_izq().setDesiredPosition(degree_right);

    moveUntilEnd(0.03);
}

void Cara::look_to(int degree) {
    ojos->getIris_der().setDesiredPosition(degree);
    ojos->getIris_izq().setDesiredPosition(degree);

    moveUntilEnd(0.1);
}

void Cara::look_to(int degree_left, int degree_right) {
    ojos->getIris_izq().setDesiredPosition(degree_left);
    ojos->getIris_der().setDesiredPosition(degree_right);

    moveUntilEnd(0.05);
}

void Cara::open_eyes() {
    //ojos.open();
    ojos->getParpado_izq().setDesiredPosition(ojos->getParpado_izq().getNeutralPosition());
    ojos->getParpado_der().setDesiredPosition(ojos->getParpado_der().getNeutralPosition());


    moveUntilEnd(0.15);
}

void Cara::close_eyes() {
    ojos->getParpado_izq().setDesiredPosition(ojos->getParpado_izq().getMaxPosition());
    ojos->getParpado_der().setDesiredPosition(ojos->getParpado_der().getMinPosition());

    moveUntilEnd(0.15);
}

void Cara::reset_motors() {
    Motor** motores = getAllMotors();

    for (int i = 0; i < cant_motores; i++) {
      motores[i]->setDesiredPosition(motores[i]->getNeutralPosition());
    }


    moveUntilEnd(0.55);
    Serial.println("MOTORES RESETEADOS");
}



Motor** Cara::getAllMotors() {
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

Motor* Cara::getMotorByPin(int pin) {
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

void Cara::moveUntilEnd(float alpha) {
    bool enPosObjetivo = true;
    do {
      enPosObjetivo = true;

      Motor** motores = getAllMotors();

      for (int i = 0; i < cant_motores; i++) {
        float actualPos = motores[i]->getActualPosition();
        float lastPos = motores[i]->getLastPosition();
        float desiredPos = motores[i]->getDesiredPosition();

        actualPos = ((desiredPos * alpha) + (lastPos * (1 - alpha)));

        lastPos = actualPos;

        motores[i]->moveToDegree(actualPos);

        motores[i]->setActualPosition(actualPos);

        enPosObjetivo = enPosObjetivo && (abs(int(actualPos) - int(desiredPos)) <= 6);
      }

      //enPosObjetivo =false;
    } while (!(enPosObjetivo));
}

void Cara::move_motor(int pin, int degree) {

}