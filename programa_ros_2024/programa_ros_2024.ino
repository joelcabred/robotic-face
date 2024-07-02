#include <ros.h>
#include <Servo.h>
#include <string.h>
#include <face_detector/ArrayInt.h>
#include <std_msgs/Int16.h>



Servo motor;

int pos = 90;

#define cant_motores 10
#define PRIMER_MOTOR 3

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




class Motor{
  private:
    int pin;
    Servo motor;
    int neutralPosition;
    int minPosition;
    int maxPosition;
    int actualPosition;
  public:
    Motor(int pin_des,Servo motor_des,int neutral,int min,int max){
      pin = pin_des;
      motor = motor_des;
      neutralPosition = neutral;
      minPosition = min;
      maxPosition = max;
      actualPosition = neutral;
    }

    void setPin(int pin_des){
      pin = pin_des;
    }
    void setNeutralPosition(int neutralPos){
      neutralPosition = neutralPos;
    }
    void setMinPosition(int min){
      minPosition = min;
    }
    void setMaxPosition(int max){
      maxPosition = max;
    }
    void setMotor(Servo motor_servo){
      motor = motor_servo;
    }

    int getPin(){
      return pin;
    }
    int getNeutralPosition(){
      return neutralPosition;
    }
    int getMinPosition(){
      return minPosition;
    }
    int getMaxPosition(){
      return maxPosition;
    }
    Servo getMotor(){
      return motor;
    }
    int getActualPosition(){
      return actualPosition;
    }

    void moveToDegree(int grado){
      if (!(grado < minPosition || grado > maxPosition)){
        this->motor.write(int(grado));
        actualPosition = grado;
      }
      else{
        Serial.println("Te pasaste del valor!");
      }
      //PONER EXCEPCION
    }
};

class Ceja{
  private:
    Servo motor1; //el de mas abajo
    Servo motor2;
  public:
    Ceja(Servo mot1, Servo mot2):motor1(mot1),motor2(mot2){
      motor1 = mot1;
      motor2 = mot2;
    }
};

class Cuello{
  private:
    Motor cuello_izq;
    Motor cuello_der;
  public:
    Cuello(Motor izq,Motor der) : cuello_izq(izq),cuello_der(der){
      cuello_izq = izq;
      cuello_der = der;
    }

    void look_up(){
      int pos_der = cuello_der.getMinPosition();
      int pos_izq = cuello_izq.getMaxPosition();

      cuello_der.moveToDegree(pos_der);
      cuello_izq.moveToDegree(pos_izq);
    }

    void look_down(){
      int pos_der = cuello_der.getMaxPosition();
      int pos_izq = cuello_izq.getMinPosition();

      cuello_der.moveToDegree(pos_der);
      cuello_izq.moveToDegree(pos_izq);
    }

    void look_up(int degree){
      int pos_der = cuello_der.getActualPosition();
      int pos_izq = cuello_izq.getActualPosition();

      pos_der-=degree;
      pos_izq+=degree;
      cuello_der.moveToDegree(pos_der);
      cuello_izq.moveToDegree(pos_izq);
    }

    void look_down(int degree){
      int pos_der = cuello_der.getActualPosition();
      int pos_izq = cuello_izq.getActualPosition();

      pos_der+=degree;
      pos_izq-=degree;
      cuello_der.moveToDegree(pos_der);
      cuello_izq.moveToDegree(pos_izq);
    }

    void look_to(int degree_left, int degree_right){
      cuello_der.moveToDegree(degree_left);
      cuello_izq.moveToDegree(degree_right);
    }


  


};

class Ojos{
  private:
    Motor iris_izq;
    Motor iris_der;
    Motor parpado_izq;
    Motor parpado_der;

  public:
    Ojos(Motor ir_izq, Motor ir_der,Motor par_izq,Motor par_der):parpado_izq(par_izq),parpado_der(par_der),iris_izq(ir_izq),iris_der(ir_der){
      iris_izq = ir_izq;
      iris_der = ir_der;
      parpado_izq = par_izq;
      parpado_der = par_der;
    }

    Motor getIris_izq(){
      return iris_izq;
    }

    Motor getIris_der(){
      return iris_der;
    }

    Motor getParpado_izq(){
      return parpado_izq;
    }

    Motor getParpado_der(){
      return parpado_der;
    }

    int* getPosActuales(){
      int pos[2];
      pos[0] = iris_izq.getActualPosition();
      pos[1] = iris_der.getActualPosition();
      return pos;
    }

    int* getLimIris(){
      int lim[2];
      lim[0] = iris_izq.getMinPosition();
      lim[1] = iris_der.getMaxPosition();
      return lim;
    }

    void open(){
      parpado_izq.moveToDegree(parpado_izq.getMaxPosition());
      parpado_der.moveToDegree(parpado_der.getMinPosition());
    }

    void close(){
      parpado_izq.moveToDegree(parpado_izq.getNeutralPosition());
      parpado_der.moveToDegree(parpado_der.getNeutralPosition());
    }

    void look_to(int degree){
      iris_izq.moveToDegree(degree);
      iris_der.moveToDegree(degree);
    }

    void look_to(int degree_left, int degree_right){
      iris_izq.moveToDegree(degree_left);
      iris_der.moveToDegree(degree_right);
    }

};


int posicionesNeutras[] = {90, 90, 90, 90, 80, 90, 90, 90, 90, 90};

Servo motores[cant_motores];

Motor parpado_der(parpado_der_pin,motores[0],90,18,90);
Motor parpado_izq(parpado_izq_pin,motores[1],80,80,150);
Motor iris_der(iris_der_pin,motores[2],90,35,145);
Motor iris_izq(iris_izq_pin,motores[3],90,35,145);
Motor cuello_der(cuello_der_pin,motores[4],90,35,145);
Motor cuello_izq(cuello_izq_pin,motores[5],90,35,145);
Motor ceja_der1(ceja_der1_pin,motores[6],90,70,100);
Motor ceja_der2(ceja_der2_pin,motores[7],90,60,100);
Motor ceja_izq1(ceja_izq1_pin,motores[8],90,70,100);
Motor ceja_izq2(ceja_izq2_pin,motores[9],90,80,120);

Ojos ojos(iris_izq,iris_der,parpado_izq,parpado_der);
Cuello cuello(cuello_izq,cuello_der);


ros::NodeHandle nh;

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

    int update(int reference, int measure){
      int error_actual = reference - measure;

      int control = kp*error_actual + ki*error_acum + kd*error_ant;

      error_ant = error_actual;
      error_acum+= error_actual;

      return control;
    }
};

PID controlador_mirada(0.5,0,0);

std_msgs::Int16 int16_msg;
ros::Publisher pub("final_degree",&int16_msg);

void callback(const face_detector::ArrayI0.nt& msg){
  int* pos = ojos.getPosActuales();
  int* lim = ojos.getLimIris();

  int x = msg.data[0];
  int y = msg.data[1];

  int degree_desired = map(x,1,100,lim[0],lim[1]);

  int final_degree = controlador_mirada.update(degree_desired,pos[0]);

  Serial.println(final_degree);

  cuello.look_down();
  delay(1000);
  cuello.look_up();
  delay(1000);

  std_msgs::Int16 msg2;
  msg2.data = final_degree;
  pub.publish(&msg2);
  
}


ros::Subscriber<face_detector::ArrayInt> sub("/face_detector/rectangle", &callback);




void setup() {
  Serial.begin(57600);
  nh.initNode();
  nh.advertise(pub);
  
  
  for(int i = 0;i<cant_motores;i++){
    motores[i].attach(i+PRIMER_MOTOR);
    delay(1000);
  }
  parpado_der.moveToDegree(int(90));
  parpado_izq.moveToDegree(int(80));
  delay(100);
  //pestania_der.moveToDegree(int(100));
  //pestania_izq.moveToDegree(int(70));
  // put your setup code here, to run once:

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
  delay(1000);
}
