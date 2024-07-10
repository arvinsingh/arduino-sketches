#include<Servo.h>

Servo motor[6];

Servo test;

int analogPin = A0;
int data;
int motorJoint = 48;//to take which joint to move
int angle;
int command;
void setup() {
  // runs once
  motor[0].attach(8);
  motor[1].attach(9);
  motor[2].attach(10);
  motor[3].attach(11);
  motor[4].attach(12);
  motor[5].attach(13);
  Serial.begin(9600);

}

void loop() {
  // runs repeatedly:
  delay(1);
  if(Serial.available())
  {
    command = Serial.read();
    
    switch(command)
    {
      case 113://ASCII code for q
      case 119:
      case 101:
      case 114:
      case 116:
              motorJoint = command;
              Serial.println(motorJoint);
              break;
      default:
              data = command;
              //to convert ASCII code to normal data
              switch(data)
              {
                case 48: data = 0;break;
                case 49: data = 1;break;
                case 50: data = 2;break;
                case 51: data = 3;break;
                case 52: data = 4;break;
                case 53: data = 5;break;
                case 54: data = 6;break;
                case 55: data = 7;break;
                case 56: data = 8;break;
                case 57: data = 9;break;
                default: break;   
              }
              //Serial.println(data);
              if (data>=0 && data <=9)
              switch(motorJoint)
              {
                case 113://code for base
                        if(data == 0)
                          motor[0].write(180);
                        else
                          motor[0].write(data*10*1.8);
                          Serial.println(data*10*1.8);
                        break;
                case 119:
                        if(data == 0)
                          motor[1].write(180);
                        else
                          motor[1].write(data*10*1.8);
                        //motor[2].write(data);
                        break;
                case 101:
                        if(data == 0)
                          motor[3].write(180);
                        else
                          motor[3].write(data*10*1.8);
                        break;
                case 114:
                        if(data == 0)
                          motor[4].write(180);
                        else
                          motor[4].write(data*10*1.8);
                        break;
                case 116:
                        if(data == 0)
                          motor[5].write(180);
                        else
                          motor[5].write(data*10*1.8);
                        break;
                default:
                        break;
              }
              break;
    }
    
  }
    
}

