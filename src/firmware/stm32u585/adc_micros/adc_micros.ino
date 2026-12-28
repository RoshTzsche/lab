#include <Arduino_RouterBridge.h>

/* This code is only to check the correct 
 behaviour of the monitor object
The ADC of the Uno Q is 14 bits, Vref = 3.3V */
void setup(){
    Monitor.begin(); // This is the monitor object 
    analogReadResolution(14);
}

void loop(){
  static int n = 0;
  static unsigned long t_prev = 0;
  
  if(n<1000){
  unsigned long t_us = micros();  
    
    if((t_us - t_prev) >= 4000){
      t_prev = t_us;
      int raw = analogRead(A0);
      
      Monitor.print(n);
      Monitor.print(",");
      Monitor.print(t_us);
      Monitor.print(",");
      Monitor.println(raw);
      
      n += 1;
    }
  }
}
