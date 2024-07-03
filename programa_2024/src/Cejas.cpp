#include "../include/Cejas.h"

Cejas::Cejas(Motor izq1, Motor izq2, Motor der1, Motor der2)
    : ceja_izq1(izq1), ceja_izq2(izq2), ceja_der1(der1), ceja_der2(der2) {
    ceja_izq1 = izq1;
    ceja_izq2 = izq2;
    ceja_der1 = der1;
    ceja_der2 = der2;
}

Motor& Cejas::getCeja_izq1() {
    return ceja_izq1;
}

Motor& Cejas::getCeja_izq2() {
    return ceja_izq2;
}

Motor& Cejas::getCeja_der1() {
    return ceja_der1;
}

Motor& Cejas::getCeja_der2() {
    return ceja_der2;
}

Motor* Cejas::getAllMotors() {
    Motor* motores = new Motor[4]{ ceja_izq1, ceja_izq2, ceja_der1, ceja_der2 };
    return motores;
}