#include <Arduino.h>
#include <Servo.h>

#define IR_PIN 34          
#define S0 14
#define S1 27
#define S2 26
#define S3 25
#define sensorOut 33      
#define ENA 5            
#define IN1 18
#define IN2 19
#define SERVO_PIN 4

Servo servo;

int redFrequency = 0;
int greenFrequency = 0;
int blueFrequency = 0;

int redMin = 20, redMax = 60;
int greenMin = 25, greenMax = 65;
int blueMin = 20, blueMax = 70;

void setup() {
  Serial.begin(115200);

  pinMode(IR_PIN, INPUT);

  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(sensorOut, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  servo.attach(SERVO_PIN);
  servo.write(90); 

  // Setup sensor warna
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW); 

  Serial.println("Sistem konveyor siap.");
}

String readColor() {
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  redFrequency = pulseIn(sensorOut, LOW);

  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  greenFrequency = pulseIn(sensorOut, LOW);

  digitalWrite(S2, LOW);
  digitalWrite(S3, HIGH);
  blueFrequency = pulseIn(sensorOut, LOW);

  Serial.print("R: "); Serial.print(redFrequency);
  Serial.print(" G: "); Serial.print(greenFrequency);
  Serial.print(" B: "); Serial.println(blueFrequency);

  if (redFrequency < greenFrequency && redFrequency < blueFrequency) {
    return "MERAH";
  } else if (greenFrequency < redFrequency && greenFrequency < blueFrequency) {
    return "HIJAU";
  } else if (blueFrequency < redFrequency && blueFrequency < greenFrequency) {
    return "BIRU";
  } else {
    return "TAK TERBACA";
  }
}

void motorJalan() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 180);
}

void motorStop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}

void loop() {
  int irState = digitalRead(IR_PIN);

  if (irState == LOW) { 
    motorStop();
    Serial.println("Objek terdeteksi, membaca warna...");

    delay(500);
    String warna = readColor();

    if (warna == "MERAH") {
      servo.write(0);
    } else if (warna == "HIJAU") {
      servo.write(90);
    } else if (warna == "BIRU") {
      servo.write(180);
    } else {
      servo.write(90);
    }

    Serial.print("Warna terdeteksi: ");
    Serial.println(warna);

    delay(1000);
    servo.write(90); 
    motorJalan();    
  } else {
    motorJalan(); 
  }
}

