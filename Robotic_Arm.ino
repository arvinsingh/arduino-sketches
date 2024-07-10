
#include <Servo.h>
#include <EEPROM.h>

#define CALIB_MAX 512
#define CALIB_MIN 100
#define SAMPLE_DELAY 100 // in ms, 50ms seems good

uint8_t recordButtonPin = 7;
uint8_t playButtonPin = 4;
uint8_t flashButton = 2;

//LED for play button
uint8_t redLED = 13;

//LED for train button
uint8_t ledPin = 12;

//check number of record readings in train mode
int number_of_reading = 0;

//servo motor pin definition
uint8_t servoPin0 = 3;
uint8_t servoPin1 = 5;
uint8_t servoPin2 = 6;
uint8_t servoPin3 = 9;

//feedback pin definition
uint8_t analogPin0 = A0;
uint8_t analogPin1 = A1;
uint8_t analogPin2 = A2;
uint8_t analogPin3 = A3;



Servo myServo1, myServo2, myServo3, myServo4; 

  
void setup() {
  //intial setup
  Serial.begin(9600);
  pinMode(recordButtonPin, INPUT);
  digitalWrite(recordButtonPin, HIGH);
  pinMode(playButtonPin, INPUT);
  pinMode(flashButton, INPUT);
  digitalWrite(flashButton, HIGH);
  digitalWrite(playButtonPin, HIGH);
  pinMode(ledPin, OUTPUT);
  pinMode(redLED, OUTPUT);
  Serial.println("Servo Record-Play started...(Prashant Sharma's Robotic Arm)");
  
  //motor pin setup 
  myServo1.attach(servoPin0);
  myServo2.attach(servoPin1);
  myServo3.attach(servoPin2);
  myServo4.attach(servoPin3);
  
  //set motors to intial position
  myServo1.write(45);
  delay(500);
  myServo2.write(20);
  delay(500);
  myServo3.write(90);
  delay(500);
  myServo4.write(90);
  delay(500);
  uint16_t address = 0;
  number_of_reading = 0;
  while(address<=512)
  {
    if(EEPROM.read(address)==90)
      break;
    else
      number_of_reading += 1;
    address++;
  }
}

void loop() {
  //flash memory
  if (! digitalRead(flashButton)) {
    uint16_t address = 0;
    delay(10);
    while (! digitalRead(recordButtonPin));
    delay(20);
    Serial.println("Flashing memory...");
    digitalWrite(ledPin, HIGH);
    digitalWrite(redLED, HIGH);
    while(address<=512){
      EEPROM.write(address, 90);
      address++;
     }
     Serial.println("Done flashing memory...");
     digitalWrite(ledPin, LOW);
    digitalWrite(redLED, LOW);
  }
  
  //start recording when record button is pressed
 if (! digitalRead(recordButtonPin)) {
   delay(10);
   // wait for button to be released
   while (! digitalRead(recordButtonPin));
   delay(20);
   // OK released!
   recordServo(servoPin0, analogPin0, recordButtonPin);
 }

 //start playing when play button is pressed
  if (! digitalRead(playButtonPin)) {
   delay(10);
   // wait for button to be released
   while (! digitalRead(playButtonPin));
   delay(20);
   // OK released!
   playServo(servoPin0, playButtonPin);
 }
}


void playServo(uint8_t servoPin0, uint8_t buttonPin) {
  uint16_t addr = 0;
  uint16_t x;
  Serial.println("Playing");
  Serial.print("Number of readings are : ");
  Serial.println(number_of_reading);
  digitalWrite(redLED, HIGH);
    //motor pin setup 
  myServo1.attach(servoPin0);
  myServo2.attach(servoPin1);
  myServo3.attach(servoPin2);
  myServo4.attach(servoPin3);
  //set initial position for all motors
  myServo1.write(45);
  myServo2.write(20);
  myServo3.write(90);
  myServo4.write(90);
  
  while (digitalRead(buttonPin)) { 
    if(number_of_reading == addr)
      break;   
    x = writeServo(addr);
    //calibration for motor 1
    if(x<129)
      x = 129;
    else if(x>303)
      x = 303;
    x = map(x, 129, 303, 0, 90);
    //calibration ends for motor 1
    myServo1.write(x);
    delay(SAMPLE_DELAY);
    addr++;
    if(number_of_reading == addr)
      break; 
    x = writeServo(addr);
    //calibration for motor 2
    if(x<200)
      x = 200;
    else if(x>425)
      x = 425;
    x = map(x, 200, 425, 0, 160);
    //calibration ends for motor 2
    myServo2.write(x);
    delay(SAMPLE_DELAY);
    addr++;
    if(number_of_reading == addr)
      break; 
    x = writeServo(addr);
    //calibration for motor 3
    if(x<91)
      x = 91;
    else if(x>513)
      x = 513;
    x = map(x, 91, 513, 0, 180);
    //calibration ends for motor 3
    myServo3.write(x);
    delay(SAMPLE_DELAY);
    addr++;
    if(number_of_reading == addr)
      break; 
    x = writeServo(addr);
    //calibration for motor 4
    if(x<389)
      x = 389;
    else if(x>500)
      x = 500;
    x = map(x, 389, 500, 90, 180);
    //check for open and close
    if(x>=135)
      x = 180;
    else
      x = 90;
    //calibration ends for motor 4
    myServo4.write(x);
    delay(SAMPLE_DELAY);
    addr++;
    if(number_of_reading == addr)
      break; 
    if (addr == 512) break;
  }
  Serial.println("Done");
  digitalWrite(redLED, LOW);
  myServo1.detach();
  myServo2.detach();
  myServo3.detach();
  myServo4.detach();
  delay(250);  
}

uint16_t writeServo(uint16_t addr)
{
  uint16_t x = EEPROM.read(addr);
    Serial.print("Reading data : "); Serial.println(x);
    if (addr==0) delay(1000); //to set motor to inital position
    return x;
}

void recordServo(uint8_t servoPin0, uint8_t analogPin, uint8_t buttonPin) {
  uint16_t addr = 0;
  number_of_reading =0;
  Serial.println("Recording");
  digitalWrite(ledPin, HIGH);
   pinMode(analogPin0, INPUT);
  pinMode(analogPin1, INPUT); 
  pinMode(analogPin2, INPUT);
  pinMode(analogPin3, INPUT);
  
  while (digitalRead(buttonPin)) {
     //do this for one motor
     uint16_t a = analogRead(analogPin0); 
     recordServoWrite(a, addr, 1);
     addr++;
     delay(SAMPLE_DELAY);
     uint16_t b = analogRead(analogPin1);
     recordServoWrite(b, addr, 2);
     addr++;
     delay(SAMPLE_DELAY);
     uint16_t c = analogRead(analogPin2);
     recordServoWrite(c, addr, 3);
     addr++;
     delay(SAMPLE_DELAY);
     uint16_t d = analogRead(analogPin3);
     recordServoWrite(d, addr, 4);
     addr++;
     delay(SAMPLE_DELAY);
     
     if (addr == 512) break;
     delay(SAMPLE_DELAY);
  }
  if (addr != 512) EEPROM.write(addr, 255);
  digitalWrite(ledPin, LOW);
  Serial.println("Done");
  number_of_reading = addr;
  delay(250);
}
void recordServoWrite(uint16_t a, uint16_t addr, int motor)
{
     Serial.print("Read analog from motor " + String(motor) +" : "); 
     Serial.println(a);
     EEPROM.write(addr, a);
}

