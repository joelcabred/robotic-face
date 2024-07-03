#include "../include/Cuello.h"

Cuello::Cuello(Motor izq, Motor der)
    : cuello_izq(izq), cuello_der(der) {
    cuello_izq = izq;
    cuello_der = der;
}

Motor& Cuello::getCuello_izq() {
    return cuello_izq;
}

Motor& Cuello::getCuello_der() {
    return cuello_der;
}

Motor* Cuello::getAllMotors() {
    Motor* motores = new Motor[2]{ cuello_izq, cuello_der };
    return motores;
}
