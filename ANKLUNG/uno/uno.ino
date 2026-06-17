String data = "";

void setup() {
  Serial.begin(9600);
  pinMode(13, OUTPUT);  // LED indikator
}

void loop() {
  if (Serial.available()) {
    data = Serial.readStringUntil('\n');
    data.trim();

    if (data == "ON") {
      digitalWrite(13, HIGH);
    }
    else if (data == "OFF") {
      digitalWrite(13, LOW);
    }
  }
}
