//Codigo prinicipal con algoritmo e I2C con el leonardo
#include <Wire.h>
#include "RTClib.h"
#include "DHT.h"

// --- Pines bomba (TB6612FNG) ---
const int PWMA = 27;
const int AIN1 = 25;
const int AIN2 = 26;
const int STBY = 33;

// --- Sensor DHT22 ---
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// --- Sensor de humedad suelo ---
#define HUMEDAD_SUELO_PIN 34

// --- RTC ---
RTC_DS3231 rtc;
DateTime fechaInicio;  // Marca el inicio del cultivo

// Comunicación
#define Boton 2
#define LED 5
#define I2C_ADDRESS 0x08

// Estado de riego
bool regando = false;

void setup() {
  Serial.begin(9600);
  delay(100);
  Wire.begin();
  dht.begin();

  Serial.println("Iniciando sistema: Bomba + RTC + DHT22 + Humedad Suelo");

  if (!rtc.begin()) {
    Serial.println("No se encontró el RTC.");
    while (1);
  }
  if (rtc.lostPower()) {
    Serial.println("RTC perdió alimentación. Configura fecha y hora.");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  fechaInicio = rtc.now(); // Día 0 inicial

  pinMode(PWMA, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, HIGH);
  analogWrite(PWMA, 0);

  pinMode(LED, OUTPUT);
  pinMode(Boton, INPUT);
}

void evalua(int hum_suelo_adc, int dia) {
  int umbralActivacion = 700;
  int umbralDesactivacion = 450;

  if (dia <= 7) {
    umbralActivacion = 2047; // 50%
  } else if (7 < dia <= 1000) {
    umbralActivacion = 2300; // 45%
  }

  if (hum_suelo_adc > umbralActivacion && !regando) {
    Serial.println("Suelo seco. Activando riego...");
    delay(500);
    digitalWrite(AIN1, HIGH);
    digitalWrite(AIN2, LOW);
    analogWrite(PWMA, 150);
    regando = true;
    delay(3000);
    analogWrite(PWMA, 0);
    regando = false;

  } else if (hum_suelo_adc <= umbralDesactivacion && regando) {
    Serial.println("Suelo húmedo. Deteniendo riego...");
    analogWrite(PWMA, 0);
    regando = false;
  } else {
    Serial.println("No se requiere cambio en riego.");
  }
}

void loop() {
  DateTime now = rtc.now();
  TimeSpan tiempoTranscurrido = now - fechaInicio;

  int diasTranscurridos = (now.unixtime() - fechaInicio.unixtime()) / 86400;
  int horas = tiempoTranscurrido.hours();
  int minutos = tiempoTranscurrido.minutes();
  int segundos = tiempoTranscurrido.seconds();

  if (Serial.available()) {
    int nuevoDia = Serial.parseInt();
    if (nuevoDia >= 0 && nuevoDia < 200) {
      fechaInicio = rtc.now() - TimeSpan(nuevoDia * 86400);
      Serial.print("Día del cultivo ajustado a: ");
      Serial.println(nuevoDia);
      while (Serial.available()) {
        Serial.read();
      }
      delay(500);  
      return;
    }
  }


  if (digitalRead(Boton) == 1) {
    Serial.println("Iniciando transmisión de datos...");

    float temperatura = dht.readTemperature();
    float humedad = dht.readHumidity();
    int humedad_suelo_adc = analogRead(HUMEDAD_SUELO_PIN);
    float porcentaje_humedad = map(humedad_suelo_adc, 4095, 0, 0, 100);

    digitalWrite(LED, HIGH);

    if (isnan(temperatura) || isnan(porcentaje_humedad)) {
      Serial.println("Sensor DHT fallado.");
      digitalWrite(LED, LOW);
      return;
    }

    //Mostrar reloj de cultivo y día
    Serial.print("Tiempo desde inicio: ");
    Serial.print(diasTranscurridos); Serial.print("d ");
    Serial.print(horas); Serial.print("h ");
    Serial.print(minutos); Serial.print("m ");
    Serial.print(segundos); Serial.println("s");

    Serial.print("Día actual del cultivo: ");
    Serial.println(diasTranscurridos);

    if (diasTranscurridos <= 7) {
      Serial.println("ADC debe ser menor a 2047 (50%)");
    } else if (diasTranscurridos > 7) {
      Serial.println("ADC debe ser menor a 2300 (45%)");
    }

    Serial.print("Humedad suelo (ADC): "); Serial.println(humedad_suelo_adc);
    Serial.print("Humedad suelo (%): "); Serial.print(porcentaje_humedad); Serial.println(" %");

    evalua(humedad_suelo_adc, diasTranscurridos);

    // Envío por I2C
    uint16_t temp_raw = (uint16_t)(temperatura * 100);
    uint16_t hum_raw = (uint16_t)(porcentaje_humedad * 100);

    Wire.beginTransmission(I2C_ADDRESS);
    Wire.write(highByte(temp_raw));
    Wire.write(lowByte(temp_raw));
    Wire.write(highByte(hum_raw));
    Wire.write(lowByte(hum_raw));
    Wire.endTransmission();

    digitalWrite(LED, LOW);
    Serial.println("Envio completado");
    delay(1000);
  }
}
