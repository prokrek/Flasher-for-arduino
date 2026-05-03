#include <Arduino.h>
#define redled 15   // Red LED pin

unsigned long realmillis;   // Current time

// LED flasher class
class flasher 
{
  bool PINbool = LOW;           // LED state
  unsigned long ledtime = 0;    // Last change time
public:
  void mig(char PIN, long millisTIMEOFF, long millisTIMEON) 
  {
    // If ON too long -> turn OFF
    if (PINbool == HIGH && realmillis - ledtime >= millisTIMEON) 
    {
      PINbool = LOW;
      digitalWrite(PIN, PINbool);
      ledtime = realmillis;
    }
    // If OFF too long -> turn ON
    else if (PINbool == LOW && realmillis - ledtime >= millisTIMEOFF) 
    {
      PINbool = HIGH;
      digitalWrite(PIN, PINbool);
      ledtime = realmillis;
    }
  }
};

flasher red;   // It must be specified after the class!

void setup() 
{
  pinMode(redled, OUTPUT);   // Set pin as output
}

void loop() 
{
  realmillis = millis();     // Update time
  red.mig(redled, 2000, 4000); // Flash LED (OFF=2s, ON=4s)
}
