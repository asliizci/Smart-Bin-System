#include "arduino_secrets.h"

#include "thingProperties.h"
#include "SPI.h"
#include "MFRC522.h"
#include <Servo.h>

#define SS_PIN 5
#define RST_PIN 21

MFRC522 mfrc522(SS_PIN, RST_PIN);

Servo myservo;

const int echo = 16;
const int trig = 17;
const int buton = 15;
const int red = 32;
const int blue = 33;
const int green = 26;

const int ser1 = 0;
const int ser2 = 90;

bool izin;
float sure, mesafe, lastTime;     

void setup() {
  
  Serial.begin(9600);
  delay(1500); 

  SPI.begin(18, 19, 23, 5);
  mfrc522.PCD_Init();
  
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(buton, INPUT);
  pinMode(red, OUTPUT);
  pinMode(blue, OUTPUT);
  pinMode(green, OUTPUT);

  myservo.attach(13);
  myservo.write(ser1);

  initProperties();

  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();
}

void loop() {
  
  ArduinoCloud.update();
  
  if(millis() - lastTime > 1000)
  {
    digitalWrite(trig, LOW);
    delayMicroseconds(5);
    digitalWrite(trig, HIGH);
    delayMicroseconds(10);
    digitalWrite(trig, LOW);
    
    sure = pulseIn(echo, HIGH);
    mesafe = sure * 0.03432 / 2;
    Serial.println(mesafe);

    if(izin == true)
    {
      if(mesafe > 10)
      {
        digitalWrite(red, LOW);
        digitalWrite(blue, LOW);
        digitalWrite(green, HIGH);
        
        if (digitalRead(buton) == 1) 
        {         
          myservo.write(ser1);   
        }
        else
        {
          myservo.write(ser2);   
        }
      }
      else
      {
        digitalWrite(red, LOW);
        digitalWrite(blue, HIGH);
        digitalWrite(green, LOW);
        
        myservo.write(ser1);
      }
    }
    else
    {
      myservo.write(ser1);
    }

    lastTime = millis();

    if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) 
    {
      return;
    }

    myservo.write(ser2);
    
    
  }
}

void onAnahtarChange()  {

  if(anahtar == true)
  {
    izin = 1;
    digitalWrite(red, LOW);
    digitalWrite(blue, LOW);
    digitalWrite(green, HIGH);
  }
  else
  {
    izin = 0;
    digitalWrite(red, HIGH);
    digitalWrite(blue, LOW);
    digitalWrite(green, LOW);
  }
  
}