#include "../include/Cara.h"
#include <stdlib.h>
Cara::Cara(Ojos* oj, Cuello* cue, Cejas* cej)
    : ojos(oj), cuello(cue), cejas(cej) {
    // ojos = oj;
    // cuello = cue;
    // cejas = cej;

    // cant_motores = 0;

    // Motor** motores_act = ojos->getAllMotors();  
    // int cantMotores_act = ojos->getCantMotores();
    
    // for (int i = 0; i < cantMotores_act; i++) {
    //     motores[i] = motores_act[i];
    // }

    // cant_motores += cantMotores_act;

    // motores_act = cuello->getAllMotors();
    // cantMotores_act = cuello->getCantMotores();

    // for (int i = 0; i < cantMotores_act; i++) {
    //     motores[i+cant_motores] = motores_act[i];
    // }

    // cant_motores += cantMotores_act;

    // motores_act = cejas->getAllMotors();
    // cantMotores_act = cejas->getCantMotores();

    // for (int i = 0; i < cantMotores_act; i++) {
    //     motores[i+cant_motores] = motores_act[i];
    // }

    // cant_motores += cantMotores_act;

    ojos = oj;
    cuello = cue;
    cejas = cej;

    motores[0] = &ojos->getIris_der();
    motores[1] = &ojos->getIris_izq();
    motores[2] = &ojos->getParpado_der();
    motores[3] = &ojos->getParpado_izq();
    motores[4] = &cuello->getCuello_der();
    motores[5] = &cuello->getCuello_izq();
    motores[6] = &cejas->getCeja_der1();
    motores[7] = &cejas->getCeja_der2();
    motores[8] = &cejas->getCeja_izq1();
    motores[9] = &cejas->getCeja_izq2();
    motores[10] = &cuello->getCuello_abajo();

    cant_motores = 11;
}

void Cara::getCantMotores() {
    return cant_motores;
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

    //moveUntilEnd(0.02);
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

void Cara::turn_neck(int degree) {
    cuello->getCuello_abajo().setDesiredPosition(degree);
    //moveUntilEnd(0.05);
}

void Cara::look_to(int degree) {
    ojos->getIris_der().setDesiredPosition(degree);
    ojos->getIris_izq().setDesiredPosition(degree);

    //moveUntilEnd(0.05);
}

void Cara::look_to(int degree_left, int degree_right) {
    ojos->getIris_izq().setDesiredPosition(degree_left);
    ojos->getIris_der().setDesiredPosition(degree_right);

    //moveUntilEnd(0.05);
}

void Cara::open_eyes() {
    //ojos.open();
    ojos->getParpado_izq().setDesiredPosition(ojos->getParpado_izq().getNeutralPosition());
    ojos->getParpado_der().setDesiredPosition(ojos->getParpado_der().getNeutralPosition());


    moveUntilEnd(0.02);
}

void Cara::close_eyes() {
    ojos->getParpado_izq().setDesiredPosition(ojos->getParpado_izq().getMaxPosition());
    ojos->getParpado_der().setDesiredPosition(ojos->getParpado_der().getMinPosition());

    moveUntilEnd(0.03);
}

void Cara::reset_motors() {
    Motor** motores = getAllMotors();

    for (int i = 0; i < cant_motores; i++) {
      motores[i]->setDesiredPosition(motores[i]->getNeutralPosition());
    }

    moveUntilEnd(0.55);
}

Motor** Cara::getAllMotors() {
    return motores;
}

Motor* Cara::getMotorByPin(int pin) {
    Motor** motores = getAllMotors();

    bool found = false;
    int i = 0;

    Motor* motor = 0;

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

        //motores[i]->setActualPosition(actualPos);

        enPosObjetivo = enPosObjetivo && (abs(int(actualPos) - int(desiredPos)) <= 6);
      }

      //enPosObjetivo =false;
    } while (!(enPosObjetivo));
}

void Cara::move_motor(int pin, int degree) {

}

float* Cara::getPosIrisActuales() {
    return ojos->getPosActuales();
}

float* Cara::getLimIris() {
    return ojos->getLimIris();
}

float Cara::getLimMinIris() {
    return ojos->getLimMinIris();
}

float* Cara::getPosCuelloActuales() {
    return cuello->getPosActuales();
}

float* Cara::getLimCuello() {
    return cuello->getLimCuello();
}

float* Cara::getNeutralPositionCuello() {
    return cuello->getNeutralPositionCuello();
}