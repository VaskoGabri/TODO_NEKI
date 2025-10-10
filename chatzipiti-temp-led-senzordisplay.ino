#define Vout0 500
#define tc 19.53

int svetlobniSenzor = A0; 
int tempSenzor = A1;
int val = 0;  

int ledPins[] = {10, 11, 12};  // Assuming 3 LEDs connected to pins 10, 11, 12

void setup() {
  Serial.begin(9600);  
  // Initialize LED pins
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
  pinMode(12, OUTPUT);
}

void posljiPodatek(char podatek){
  digitalWrite(10, LOW);
  digitalWrite(11, LOW);
  digitalWrite(12, LOW);
  int i = 0;
  for(i = 0; i < 8; i++){
    if(podatek & B00000001){
      digitalWrite(12, HIGH);
    } else {
      digitalWrite(12, LOW);
    }
    digitalWrite(10, HIGH);
    digitalWrite(10, LOW);
    podatek = podatek >> 1;
  }
  digitalWrite(11, HIGH);
  digitalWrite(11, LOW);
}

void loop() {
  // Read temperature sensor value
  int Temp_val = analogRead(tempSenzor);
  float temp = Temp_val * (5000.0 / 1024.0);  // Convert to mV
  temp = temp - Vout0;
  temp = temp / tc;  // Final temperature in Celsius
  
  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.println(" °C");

  // Map temperature to range for LEDs between 20°C and 23°C
  // We want the LED representation to scale from 20°C to 23°C, so 20°C = 0 and 23°C = 7
  int mappedTemp = map(temp, 20, 23, 0, 7);  // Map temperature from 20°C to 23°C to 0-7 range (3 bits)

  // Ensure mappedTemp is within the 0-7 range (if temp is outside the bounds)
  if (mappedTemp < 0) mappedTemp = 0;
  if (mappedTemp > 7) mappedTemp = 7;

  // Display on LEDs based on mapped temperature
  byte ledData = 0;  // Store LED on/off state
  
  if (mappedTemp >= 1) ledData |= B00000001;  // First LED
  if (mappedTemp >= 2) ledData |= B00000010;  // Second LED
  if (mappedTemp >= 3) ledData |= B00000100;  // Third LED
  if (mappedTemp >= 4) ledData |= B00001000;  // Third LED
  if (mappedTemp >= 5) ledData |= B00010000;  // Thrd LED
  if (mappedTemp >= 6) ledData |= B00100000;  //  LED
  if (mappedTemp >= 7) ledData |= B01000000;  //  LED
  if (mappedTemp >= 8) ledData |= B10000000;  
  
  // Send data to LEDs
  posljiPodatek(ledData);
  
  delay(500);  // Delay for readability
}
