int water, clean, fb1, fb2, fb3;
int servoAngle=1500;
char serialData;
void setup() 
{
  pinMode(2, OUTPUT);
  pinMode(7, INPUT);
  pinMode(8, INPUT);
  pinMode(9, INPUT);
  pinMode(10, INPUT);
  pinMode(11, INPUT);
  pinMode(13, OUTPUT);
  Serial.begin(1200);
  delay(1000);
}
void loop() 
{
  water = digitalRead(7);
  clean = digitalRead(8);
  fb1 = digitalRead(9);
  fb2 = digitalRead(10);
  fb3 = digitalRead(11);
  
  if(!water)
  {
    Serial.println("Water@f");
    serialData = 1;
    delay(500);
  }
  else if(!clean)
  {
    Serial.println("Clean@f");
    serialData = 0;
    delay(500);
  }
  else if(!fb1)
  {
    Serial.println(1);
    delay(500);
  }
  else if(!fb2)
  {
    Serial.println(2);
    delay(500);
  }
  else if(!fb3)
  {
    Serial.println(3);
    delay(500);
  }

  if (serialData == 0)
    servoAngle = 2500;
  else if (serialData == 1)
    servoAngle = 700;
  digitalWrite(2, HIGH);
  delayMicroseconds(servoAngle);
  digitalWrite(2, LOW);
  delay(15);


}

