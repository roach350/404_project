#include <Temperature_LM75_Derived.h>
Generic_LM75 temperature;


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
   Wire.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
    Serial.print("Temperature = ");
  Serial.print(temperature.readTemperatureC());
  Serial.println(" C");

  delay(250);

}
