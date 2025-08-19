#include <Arduino.h>
#include <Ufox.h>

#define LED1 5

Ufox wisol(true); 

void setup() {
  pinMode(LED1, OUTPUT);
  digitalWrite(LED1, LOW);

  Serial.begin(9600);
  delay(1000);
  Serial.println("Receptor listo");

  
  wisol.begin(9600, Serial2);
}

void loop() {
  
  String respuesta = wisol.command("AT$RL");

  if (respuesta.length() == 0) {
    Serial.println("No se recibió ningún dato.");
    wisol.RST();
    delay(200);
    wisol.SLEEP();
    return;
  }

  if (respuesta.startsWith("RX=")) {
    
    respuesta = respuesta.substring(3);
    respuesta.replace(" ", ""); 
    Serial.println("---- CADENA RECIBIDA ----");
    Serial.println("Mensaje RAW (HEX): " + respuesta);
    Serial.println("-------------------------");

    digitalWrite(LED1, HIGH);
    delay(5000);
    digitalWrite(LED1, LOW);
    delay(300);
  }

  delay(5000);  
}