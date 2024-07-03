#include "../include/Ojos.h"

Ojos::Ojos(Motor ir_izq, Motor ir_der, Motor par_izq, Motor par_der)
    : parpado_izq(par_izq), parpado_der(par_der), iris_izq(ir_izq), iris_der(ir_der) {
    iris_izq = ir_izq;
    iris_der = ir_der;
    parpado_izq = par_izq;
    parpado_der = par_der;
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

int* Ojos::getPosActuales() {
    int pos[2];
    pos[0] = iris_izq.getActualPosition();
    pos[1] = iris_der.getActualPosition();
    return pos;
}

int* Ojos::getLimIris() {
    int lim[2];
    lim[0] = iris_izq.getMinPosition();
    lim[1] = iris_der.getMaxPosition();
    return lim;
}