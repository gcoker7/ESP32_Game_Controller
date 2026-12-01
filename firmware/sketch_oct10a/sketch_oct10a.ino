void setup() {
  Serial.begin(115200);
  pinMode(34, INPUT);
  pinMode(35, INPUT);
}

void loop() {
  Serial.print("X: ");
  Serial.print(analogRead(34));
  Serial.print(" | Y: ");
  Serial.println(analogRead(35));

  delay(100);
}