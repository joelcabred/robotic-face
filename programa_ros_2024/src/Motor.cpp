#include "../include/Motor.h"
#include "../include/ValorInvalido.h"

Motor::Motor(int pin_des, Servo* motor_des, int neutral, int min, int max) {
    pin = pin_des;
    motor = motor_des;
    neutralPosition = neutral;
    minPosition = min;
    maxPosition = max;
    actualPosition = neutral;
    lastPosition = actualPosition;
    desiredPosition = actualPosition;
}

Motor::Motor(const Motor& other) {
    pin = other.pin;
    motor = other.motor;
    neutralPosition = other.neutralPosition;
    minPosition = other.minPosition;
    maxPosition = other.maxPosition;
    actualPosition = other.actualPosition;
    lastPosition = other.lastPosition;
    desiredPosition = other.desiredPosition;
}

void Motor::setPin(int pin_des) {
    pin = pin_des;
}

void Motor::setNeutralPosition(float neutralPos) {
    neutralPosition = neutralPos;
}

void Motor::setActualPosition(float actualPos) {
    lastPosition = actualPosition;
    actualPosition = actualPos;
}

void Motor::setLastPosition(float lastPos) {
    lastPosition = lastPos;
}

void Motor::setDesiredPosition(float desiredPos) {
    desiredPosition = desiredPos;
}

void Motor::setMinPosition(int min) {
    minPosition = min;
}

void Motor::setMaxPosition(int max) {
    maxPosition = max;
}

void Motor::setMotor(Servo* motor_servo) {
    motor = motor_servo;
}

int Motor::getPin() {
    return pin;
}
int Motor::getNeutralPosition() {
    return neutralPosition;
}
int Motor::getMinPosition() {
    return minPosition;
}
int Motor::getMaxPosition() {
    return maxPosition;
}
Servo* Motor::getMotor() {
    return motor;
}
float Motor::getActualPosition() {
    return actualPosition;
}
float Motor::getLastPosition() {
    return lastPosition;
}
float Motor::getDesiredPosition() {
    return desiredPosition;
}

bool Motor::moveToDegree(float grado) {
    if (!(grado < minPosition || grado > maxPosition)) {
        this->motor->write(int(grado));
        setActualPosition(grado);
    } else {
        return false;
    }
    return true;
}