/* =========================
   DEKLARASI MOTOR
========================= */
// [PWM, IN1, IN2]
const int motor1[3]  = {A0, 46, 48}; // sol bawah
const int motor2[3]  = {A0, 42, 44}; // la bawah
const int motor3[3]  = {A0, 38, 40}; // si bawah
const int motor4[3]  = {A0, 34, 36}; // do
const int motor5[3]  = {A0, 30, 32}; // re
const int motor6[3]  = {A1, 26, 28}; // mi
const int motor7[3]  = {A1, 22, 24}; // fa
const int motor8[3]  = {A1, 47, 49}; // fa2
const int motor9[3]  = {A1, 43, 45}; // sol
const int motor10[3] = {A1, 39, 41}; // la
const int motor11[3] = {A2, 35, 37}; // si
const int motor12[3] = {A2, 31, 33}; // do atas
const int motor13[3] = {A2, 27, 29}; // re atas
const int motor14[3] = {A2, 23, 25}; // mi atas

int durasi = 600; // durasi default nada (ms)

/* =========================
   SETUP
========================= */
void setup() {
  Serial.begin(9600);
  Serial1.begin(115200); // komunikasi dari ESP32

  for (int i = 0; i < 3; i++) {
    pinMode(motor1[i], OUTPUT);
    pinMode(motor2[i], OUTPUT);
    pinMode(motor3[i], OUTPUT);
    pinMode(motor4[i], OUTPUT);
    pinMode(motor5[i], OUTPUT);
    pinMode(motor6[i], OUTPUT);
    pinMode(motor7[i], OUTPUT);
    pinMode(motor8[i], OUTPUT);
    pinMode(motor9[i], OUTPUT);
    pinMode(motor10[i], OUTPUT);
    pinMode(motor11[i], OUTPUT);
    pinMode(motor12[i], OUTPUT);
    pinMode(motor13[i], OUTPUT);
    pinMode(motor14[i], OUTPUT);
  }
}

/* =========================
   FUNGSI MAIN MOTOR
========================= */
void mainkanNada(const int motor[3], int waktu) {
  unsigned long start = millis();

  while (millis() - start < waktu) {
    analogWrite(motor[0], 70);
    digitalWrite(motor[1], HIGH);
    digitalWrite(motor[2], LOW);
    delay(60);

    digitalWrite(motor[1], LOW);
    digitalWrite(motor[2], HIGH);
    delay(60);
  }

  analogWrite(motor[0], 0);
  digitalWrite(motor[1], LOW);
  digitalWrite(motor[2], LOW);
}

/* =========================
   SWITCH PERINTAH ESP32
========================= */
void playFromESP(int cmd) {
  switch (cmd) {
    case 1:  mainkanNada(motor1,  durasi); break;
    case 2:  mainkanNada(motor2,  durasi); break;
    case 3:  mainkanNada(motor3,  durasi); break;
    case 4:  mainkanNada(motor4,  durasi); break;
    case 5:  mainkanNada(motor5,  durasi); break;
    case 6:  mainkanNada(motor6,  durasi); break;
    case 7:  mainkanNada(motor7,  durasi); break;
    case 8:  mainkanNada(motor8,  durasi); break;
    case 9:  mainkanNada(motor9,  durasi); break;
    case 10: mainkanNada(motor10, durasi); break;
    case 11: mainkanNada(motor11, durasi); break;
    case 12: mainkanNada(motor12, durasi); break;
    case 13: mainkanNada(motor13, durasi); break;
    case 14: mainkanNada(motor14, durasi); break;
    default:
      Serial.println("Perintah tidak valid");
  }
}

/* =========================
   LOOP (TERIMA DARI ESP)
========================= */
void loop() {
  if (Serial1.available()) {
    int cmd = Serial1.read();
  
    Serial.print("ESP Kirim: ");
    Serial.println(cmd);

    playFromESP(cmd);
  }
}
