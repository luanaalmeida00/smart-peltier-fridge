#include <SoftwareSerial.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define ONE_WIRE_BUS 5

OneWire oneWire(ONE_WIRE_BUS);

DallasTemperature sensors(&oneWire);

float Celsius = 0;

SoftwareSerial bluetooth(2, 3);

char mensagemBt = 0;

const int relayPin = 9;
const int buzzerPin = 7;
const int trigPin = 10;
const int echoPin = 11;
const int verdePin = 12;
const int vermelhoPin = 13;

float duracao, distancia;

void setup() {
  pinMode(buzzerPin, OUTPUT);
  pinMode(verdePin, OUTPUT);
  pinMode(vermelhoPin, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(relayPin, OUTPUT);
  pinMode(echoPin, INPUT);
  sensors.begin();
  Serial.begin(9600);
  bluetooth.begin(9600); 
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duracao = pulseIn(echoPin, HIGH);
  distancia = (duracao*.0343)/2;

  mensagemBt = bluetooth.read();
  Serial.println("mensagem bluetooth:");
  Serial.println(mensagemBt);

  if(mensagemBt == '1'){
    digitalWrite(relayPin, HIGH);
    
  } else if (mensagemBt ==  '0') {
    digitalWrite(relayPin, LOW);
  }

  sensors.requestTemperatures();

  Celsius = sensors.getTempCByIndex(0);
  Serial.println(Celsius);
  
  if (distancia > 10) {  // Se distância maior que 5cm
    digitalWrite(vermelhoPin, LOW);
    digitalWrite(verdePin, LOW);
    noTone(buzzerPin);
  } else {  // Se distância menor ou igual a 5cm
    if (Celsius > 5) {
        digitalWrite(vermelhoPin, HIGH);
        digitalWrite(verdePin, LOW);
        noTone(buzzerPin);
    } else {
        digitalWrite(verdePin, HIGH);
        digitalWrite(vermelhoPin, LOW);
        tone(buzzerPin, 1000);
    }
  }
  
  bluetooth.print(Celsius); //send distance to MIT App
  delay(1000);
}
