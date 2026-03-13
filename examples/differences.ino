#include "SoftTimer.h"

unsigned long started,ended;

unsigned long now;
unsigned long last;

void setup()
{
  pinMode( LED_BUILTIN, OUTPUT );
  Serial.begin(115200);
  Serial.println();    
  Serial.println("Started...");
}

void loop()
{    
    SoftTimer update( &millis ); // TimerRun() false at the begin so there is no waiting befor the first change
    // SoftTimer
    unsigned long cycles = 0;
    int i = 0;    
    started = millis();
    while( i < 11 )
    {        
        if( !update.TimerRun() )
        {
            update.TimerStart(1000);
            digitalWrite( LED_BUILTIN, !digitalRead( LED_BUILTIN ));
            i++;
        }        
        cycles++;
    }
    ended = millis();
    Serial.print("Blink with SoftTimer: ");
    Serial.print(cycles);Serial.print(" cycles in ");Serial.print(ended - started );Serial.println(" milliseconds");
    
    // millis
    cycles = 0;
    i=0;
    started = millis();
    last = millis() - 1000; // not to wait for a second at first time.
    while( i < 11 )
    {
        now = millis();
        if( now - last >= 1000 )
        {
            last = now;
            digitalWrite( LED_BUILTIN, !digitalRead( LED_BUILTIN ));
            i++;
        }        
        cycles++;
    }    
    ended = millis();
    Serial.print("Blink using millis  : ");
    Serial.print(cycles);Serial.print(" cycles in ");Serial.print(ended - started );Serial.println(" milliseconds");    
}
