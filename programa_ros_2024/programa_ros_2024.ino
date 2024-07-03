#include <ros.h>
#include <Servo.h>
#include <string.h>
#include <face_detector/ArrayInt.h>
#include <std_msgs/Int16.h>
#include "include/Motor.h"
#include "include/Cara.h"

ros::NodeHandle nh;



Servo motor;

int pos = 90;

#define cant_motores 10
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


Ojos ojos(iris_izq,iris_der,parpado_izq,parpado_der);
Cuello cuello(cuello_izq,cuello_der);
Cejas cejas(ceja_izq1, ceja_izq2, ceja_der1, ceja_der2);

Cara cara(&ojos, &cuello, &cejas);




std_msgs::Int16 int16_msg;
ros::Publisher pub_final("degree/final",&int16_msg);
ros::Publisher pub_desired("degree/desired",&int16_msg);

void callback(const face_detector::ArrayInt& msg){

  PID controlador_mirada(1,1,3);

  
  float* pos = cara.getPosIrisActuales();
  float* lim = cara.getLimIris();

  int x = msg.data[0];
  int y = msg.data[1];

  int degree_desired = map(x,1,100,lim[0],lim[1]);


  float final_degree = controlador_mirada.update(degree_desired,pos[0]);

  Serial.println(final_degree);

  cara.look_to(final_degree+pos[0]);

  std_msgs::Int16 msg2;
  msg2.data = final_degree;
  pub_final.publish(&msg2);

  msg2.data = degree_desired;
  pub_desired.publish(&msg2);
  
}


ros::Subscriber<face_detector::ArrayInt> sub("/face_detector/rectangle", &callback);

void setup() {
  Serial.begin(57600);
  nh.initNode();
  nh.advertise(pub_final);
  nh.advertise(pub_desired);

  nh.subscribe(sub);
  
  
  for (int i = 0; i < cant_motores; i++) {
    motores[i].attach(i + PRIMER_MOTOR);
    delay(1000);
  }

  cara.reset_motors();
  Serial.println("MOTORES RESETEADOS");

}

void loop() {
  /*for(int i = -30;i<=10;i+=1){
    ceja_izq2.moveToDegree(90-i);
    ceja_der2.moveToDegree(90+i);
    Serial.print(int(90-i));
    Serial.print(' ');
    Serial.println(int(90+i));
    delay(100);
  }*/
  nh.spinOnce();
  delay(1);
}
