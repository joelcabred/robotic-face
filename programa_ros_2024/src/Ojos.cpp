#include "../include/Ojos.h"

Ojos::Ojos(Motor ir_izq, Motor ir_der, Motor par_izq, Motor par_der)
    : parpado_izq(par_izq), parpado_der(par_der), iris_izq(ir_izq), iris_der(ir_der) {
    iris_izq = ir_izq;
    iris_der = ir_der;
    parpado_izq = par_izq;
    parpado_der = par_der;

    cant_motores = 4;
}

Motor& Ojos::getIris_izq() {
    return iris_izq;
}

Motor& Ojos::getIris_der() {
    return iris_der;
}

Motor& Ojos::getParpado_izq() {
    return parpado_izq;
}

Motor& Ojos::getParpado_der() {
    return parpado_der;
}

float* Ojos::getPosActuales() {
    static float pos[2];
    pos[0] = iris_izq.getActualPosition();
    pos[1] = iris_izq.getActualPosition();
    return pos;
}

float* Ojos::getLimIris() {
    static float lim[2];
    lim[0] = (&iris_izq)->getMinPosition();
    lim[1] = (&iris_izq)->getMaxPosition();
    return lim;
}

Motor** Ojos::getAllMotors() {
    Motor* motors[4];
    motors[0] = &iris_izq;
    motors[1] = &iris_der;
    motors[2] = &parpado_izq;
    motors[3] = &parpado_der;
    return motors;
}

int Ojos::getCantMotores() {
    return cant_motores;
}

float Ojos::getLimMinIris() {
    return iris_izq.getMinPosition();
}