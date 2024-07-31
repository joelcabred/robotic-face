#include "../include/Cuello.h"

Cuello::Cuello(Motor izq, Motor der, Motor centro)
    : cuello_izq(izq), cuello_der(der), cuello_abajo(centro) {
    cuello_izq = izq;
    cuello_der = der;
    cuello_abajo = centro;

    cant_motores = 3;
}

Motor& Cuello::getCuello_izq() {
    return cuello_izq;
}

Motor& Cuello::getCuello_der() {
    return cuello_der;
}

Motor& Cuello::getCuello_abajo() {
    return cuello_abajo;
}

Motor** Cuello::getAllMotors() {
    Motor* motors[3];
    motors[0] = &cuello_izq;
    motors[1] = &cuello_der;
    motors[2] = &cuello_abajo;
    return motors;
}

int Cuello::getCantMotores() {
    return cant_motores;
}

float* Cuello::getPosActuales() {
    static float pos[3];
    pos[0] = cuello_izq.getActualPosition();
    pos[1] = cuello_der.getActualPosition();
    pos[2] = cuello_abajo.getActualPosition();

    return pos;
}

float* Cuello::getLimCuello() {
    static float lim[4];
    lim[0] = cuello_izq.getMinPosition();
    lim[1] = cuello_izq.getMaxPosition();
    lim[2] = cuello_abajo.getMinPosition();
    lim[3] = cuello_abajo.getMaxPosition();
    return lim;
}

float* Cuello::getNeutralPositionCuello() {
    static float neutral[3];
    neutral[0] = cuello_izq.getNeutralPosition();
    neutral[1] = cuello_der.getNeutralPosition();
    neutral[2] = cuello_abajo.getNeutralPosition();
    return neutral;
}

