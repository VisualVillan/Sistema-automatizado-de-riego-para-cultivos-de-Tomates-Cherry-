#ifndef Ufox_h
#define Ufox_h

#include "Arduino.h"
//Este archivo ha sido copiado

class Ufox
{
  public:
    Ufox();
    Ufox(bool _dbg);
    Ufox(bool _dbg, uint8_t _rst_ws);
    void debug(bool _dbg);
    void begin(uint16_t _baudio, HardwareSerial &serial); // Añadir un parámetro para el puerto serie
    String command(String _cmd);
    String command2(String _cmd);
    String ID();
    String PAC();
    uint16_t TEMP();
    uint16_t VOLT();
    void RST();
    String SLEEP();
    String SEND(uint32_t _dataint);
    String SEND(String _datastr);
    String SEND_RCV(uint32_t _dataint_rcv);
    String SEND_RCV(String _datastr_rcv);
    
  private:
    bool dbg;
    uint16_t baudio;
    uint8_t pin_rst_wisol;
    String cmd;
    char cadena_cad[40];
    uint8_t i;
    char caracter;
    uint32_t dataint;
    uint32_t dataint_rcv;
    String datastr;
    String datastr_rcv;
    HardwareSerial *serial; // Apuntador al objeto de puerto serie
};

#endif