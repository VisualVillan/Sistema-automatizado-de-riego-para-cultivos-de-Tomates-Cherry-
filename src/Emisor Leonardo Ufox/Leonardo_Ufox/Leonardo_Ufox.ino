#include <Wire.h>
#include <Ufox.h>

#define I2C_ADDRESS 0x08

Ufox wisol;

char Msg_Recibido[100] = "";
volatile bool datos_recibidos = false;  // Flag de evento
uint8_t datos[4];  // Almacén de datos recibidos

void setup() {
  Serial.begin(9600);
  delay(2000);
  Serial.println("Debug: setup() iniciado");

  wisol.begin(9600);        
  Wire.begin(I2C_ADDRESS);  
  Wire.onReceive(recibirDatos);  // Se activa al recibir datos por I2C

  Serial.println("Leonardo listo como esclavo I2C");
}

void loop() {
  if (datos_recibidos) {
    // Formatear los datos a string hexadecimal
    sprintf(Msg_Recibido, "%02X%02X%02X%02X", datos[0], datos[1], datos[2], datos[3]);

    Serial.println("----> Dato Recibido:");
    Serial.println(Msg_Recibido);

    // Envío a Sigfox usando el formato tradicional del ejemplo
    Serial.println("\n[Ufox - Envío de datos]");
    wisol.RST();  // Reinicia el módulo antes de enviar
    delay(300);   // Espera breve para estabilidad

    String respuesta = wisol.command("AT$SL=" + String(Msg_Recibido));
    Serial.println("Respuesta Sigfox: " + respuesta);

    wisol.SLEEP();  // Dormir módulo tras el envío

    // Limpiar el flag para esperar el siguiente mensaje
    datos_recibidos = false;
  }
}

void recibirDatos(int cantidad) {
  if (cantidad < 4) {
    Serial.println("Menos de 4 bytes recibidos.");
    return;
  }

  for (int i = 0; i < 4 && Wire.available(); i++) {
    datos[i] = Wire.read();
  }

  datos_recibidos = true;  // Señal para que loop procese el mensaje
}
