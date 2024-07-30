#include <ros.h>
#include <Servo.h>
#include <string.h>
#include <face_detector/ArrayInt.h>
// #include <face_detector/ArrayPair.h>
// #include <face_detector/ArrayEyebrows.h>
#include <std_msgs/Int16.h>
#include "include/Motor.h"
#include "include/Cara.h"

ros::NodeHandle nh;



Servo motor;

int pos = 90;

#define cant_motores 11
#define PRIMER_MOTOR 3

#define MIN_PIN 3
#define MAX_PIN 12

#define parpado_der_pin 3  //90
#define parpado_izq_pin 4  //90
#define iris_der_pin 5       //90
#define iris_izq_pin 6       //90
#define cuello_der_pin 7
#define cuello_izq_pin 8
#define ceja_der1_pin 9 //la de mas abajo
#define ceja_der2_pin 10
#define ceja_izq2_pin 12
#define ceja_izq1_pin 11 //la de mas abajo
#define cuello_abajo_pin 13

class PID{
  private:
    float kp = 0;
    float kd = 0;
    float ki = 0; 

    int error_ant = 0; 
    int error_acum = 0;
  
  public:
    PID(int kp_n,int ki_n,int kd_n){
      kp = kp_n;
      ki = ki_n;
      kd = kd_n;

      error_ant = 0;
      error_acum = 0;
    }

    float update(float reference, float measure){
      float error_actual = reference - measure;

      float control = kp*error_actual + ki*error_acum + kd*error_ant;

      error_ant = error_actual;
      error_acum+= error_actual;

      return control;
    }
};

Servo motores[cant_motores];

Motor parpado_der(parpado_der_pin, &motores[0], 90, 18, 90);
Motor parpado_izq(parpado_izq_pin, &motores[1], 80, 80, 150);
Motor iris_der(iris_der_pin, &motores[2], 90, 35, 145);
Motor iris_izq(iris_izq_pin, &motores[3], 90, 35, 145);
Motor cuello_der(cuello_der_pin, &motores[4], 90, 35, 145);
Motor cuello_izq(cuello_izq_pin, &motores[5], 90, 35, 145);
Motor ceja_der1(ceja_der1_pin, &motores[6], 90, 70, 100);
Motor ceja_der2(ceja_der2_pin, &motores[7], 90, 60, 100);
Motor ceja_izq1(ceja_izq1_pin, &motores[8], 90, 70, 100);
Motor ceja_izq2(ceja_izq2_pin, &motores[9], 90, 80, 120);
Motor cuello_abajo(cuello_abajo_pin,&motores[10],90,30,180);


Ojos ojos(iris_izq,iris_der,parpado_izq,parpado_der);
Cuello cuello(cuello_izq,cuello_der,cuello_abajo);
Cejas cejas(ceja_izq1, ceja_izq2, ceja_der1, ceja_der2);

Cara cara(&ojos, &cuello, &cejas);

unsigned long ultimoPestaneo;
unsigned long tiempoPestaneo;


std_msgs::Int16 int16_msg;
ros::Publisher pub_final("degree/final",&int16_msg);
ros::Publisher pub_desired("degree/desired",&int16_msg);

PID controlador_mirada(1,0.5,0.5);
PID controlador_cuello(1.2,0.5,0.5);
PID controlador_cuello_abajo(1,0,0);

bool looking_left = false;
bool looking_right = false;

void callback(const face_detector::ArrayInt& msg){

  float* pos_iris = cara.getPosIrisActuales();
  float* pos_cuello = cara.getPosCuelloActuales();
  float* posNeutraCuello = cara.getNeutralPositionCuello();

  float* lim_iris = cara.getLimIris();
  float* lim_cuello = cara.getLimCuello();
  
  int x = msg.data[0];
  int y = msg.data[1];

  int degree_desired_iris = map(x,1,100,lim_iris[0],lim_iris[1]);
  int degree_desired_cuello = map(y,1,100,lim_cuello[1],lim_cuello[0]);
  int degree_desired_cuello_abajo = 90;

  float final_degree_cuello_abajo = 0;

  if(x >= 80){
    if(!looking_right){
      degree_desired_cuello_abajo = map(x,80,90,posNeutraCuello[2],lim_cuello[2]);
      // final_degree_cuello_abajo = controlador_cuello_abajo.update(degree_desired_cuello_abajo,pos_cuello[2]);
      cara.turn_neck(degree_desired_cuello_abajo);
      looking_right = true;
    }
    if(looking_left){
      looking_right = false;
    }
  }
  else if(x <= 20){
    if(!looking_left){
      degree_desired_cuello_abajo = map(x,0,20,lim_cuello[3],posNeutraCuello[2]);
      // final_degree_cuello_abajo = controlador_cuello_abajo.update(degree_desired_cuello_abajo,pos_cuello[2]);
      cara.turn_neck(degree_desired_cuello_abajo);
      looking_left = true;
    }
    if(looking_right){
      looking_left = false;
    }
  }


  float final_degree_iris = controlador_mirada.update(degree_desired_iris,pos_iris[0]);
  float final_degree_cuello = controlador_cuello.update(degree_desired_cuello,pos_cuello[0]);

  if (degree_desired_cuello > lim_cuello[0] && degree_desired_cuello < lim_cuello[1]){
    final_degree_cuello = controlador_cuello.update(degree_desired_cuello,pos_cuello[0]);
    cara.raise_neck(final_degree_cuello);
  }

  cara.look_to(pos_iris[0]+final_degree_iris);
  
  cara.moveUntilEnd(0.03);

  // std_msgs::Int16 msg2;
  
  // msg2.data = pos_cuello[2];
  // pub_desired.publish(&msg2);

  // msg2.data = final_degree_cuello_abajo;
  // pub_final.publish(&msg2);

  // msg2.data = final_degree_cuello_abajo;
  // pub_desired.publish(&msg2);
}

// void callback_eyebrows(const face_detector::ArrayEyebrows msg){
//   ArrayPairs* eyebrow_left = msg.eyebrows[0].pairs;
//   ArrayPairs* eyebrow_right = msg.eyebrows[1].pairs;

//   int eyebrow_left_desired = eyebrow_left[4].data;
//   int eyebrow_right_desired = eyebrow_right[0].data;
// }

ros::Subscriber<face_detector::ArrayInt> sub("/face_detector/rectangle", &callback);
//ros::Subscriber<face_detector::ArrayEyebrows> sub_eyebrows("/face_detector/eyebrows",&callback_eyebrows);

void setup() {
  Serial.begin(57600);
  nh.initNode();
  nh.advertise(pub_final);
  nh.advertise(pub_desired);

  nh.subscribe(sub);
  //nh.subscribe(sub_eyebrows);  
  
  for (int i = 0; i < cant_motores; i++) {
    motores[i].attach(i + PRIMER_MOTOR);
    delay(1000);
  }

  cara.reset_motors();
  Serial.println("MOTORES RESETEADOS");

  ultimoPestaneo = millis();
  tiempoPestaneo = random(2,8)*1000;

}

void loop() {
  //pestañeo cada random segundos entre 2 y 8 segundos
  //get random number between 2 and 8
  
  if (millis() - ultimoPestaneo > tiempoPestaneo) {
    cara.close_eyes();
    delay(50);
    cara.open_eyes();
    ultimoPestaneo = millis();
    tiempoPestaneo = random(8,16)*1000;
  }

  nh.spinOnce();
  delay(1);
}
