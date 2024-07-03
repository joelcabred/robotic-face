#include "../include/Cejas.h"

Cejas::Cejas(Motor izq1, Motor izq2, Motor der1, Motor der2)
    : ceja_izq1(izq1), ceja_izq2(izq2), ceja_der1(der1), ceja_der2(der2) {
    ceja_izq1 = izq1;
    ceja_izq2 = izq2;
    ceja_der1 = der1;
    ceja_der2 = der2;
    cant_motores = 4;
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

Motor** Cejas::getAllMotors() {
    Motor* motors[4];
    motors[0] = &ceja_izq1;
    motors[1] = &ceja_izq2;
    motors[2] = &ceja_der1;
    motors[3] = &ceja_der2;
    return motors;
}

int Cejas::getCantMotores() {
    return cant_motores;
}
