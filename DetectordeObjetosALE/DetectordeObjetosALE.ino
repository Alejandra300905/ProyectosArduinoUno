#include <Servo.h>

const int trigPin = 10;
const int echoPin = 11;
const int buzzer = 6;

long duration;
int distance;
Servo myServo;

void setup(){
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);
  myServo.attach(12);
}

void loop(){
  for(int i = 15; i <= 165; i++){
    myServo.write(i);
    delay(30);

    distance = calculateDistance();
    activarAlerta(distance);

    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }

  delay(200); // pausa suave

  for(int i = 165; i >= 15; i--){
    myServo.write(i);
    delay(30);

    distance = calculateDistance();
    activarAlerta(distance);

    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }
}

int calculateDistance(){
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  return distance;
}

void activarAlerta(int distancia){
  // Aumentamos el rango para asegurar que sí entre
  if(distancia > 0 && distancia < 100){
    // tono más agudo cuando está más cerca
    int frecuencia = map(distancia, 0, 100, 2000, 500);

    tone(buzzer, frecuencia);
  } else {
    noTone(buzzer);
  }
}