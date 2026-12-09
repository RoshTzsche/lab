#include <Arduino_RouterBridge.h>

/* This code is only to check the correct 
 behaviour of the monitor object
The ADC of the Uno Q is 12 bits, Vref = 3.3V */
void setup(){
    Monitor.begin(); // This is the monitor object 
    analogReadResolution(12);
}

void loop(){
    int raw = analogRead(A0);
    Monitor.println(raw);
    delay(200);
}
