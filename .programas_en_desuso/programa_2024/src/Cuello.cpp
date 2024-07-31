#include "../include/Cuello.h"

Cuello::Cuello(Motor izq, Motor der)
    : cuello_izq(izq), cuello_der(der) {
    cuello_izq = izq;
    cuello_der = der;

    cant_motores = 2;
}

Motor& Cuello::getCuello_izq() {
    return cuello_izq;
}

Motor& Cuello::getCuello_der() {
    return cuello_der;
}

Motor** Cuello::getAllMotors() {
    Motor* motors[2];
    motors[0] = &cuello_izq;
    motors[1] = &cuello_der;
    return motors;
}

int Cuello::getCantMotores() {
    return cant_motores;
}
