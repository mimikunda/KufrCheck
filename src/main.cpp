#ifndef LED_BUILTIN
#define LED_BUILTIN 2  // Common on classic ESP32 DevKit boards
#endif

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(500);
  digitalWrite(LED_BUILTIN, LOW);
  delay(500);
}
