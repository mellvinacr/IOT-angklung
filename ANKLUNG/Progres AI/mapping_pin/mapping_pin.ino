// --- DEFINISI STRUKTUR MOTOR (PWM/EN, IN1, IN2) ---
struct MotorPins {
  int en;  // PWM pin
  int in1; // D1
  int in2; // D2
};

// --- MAPPING PIN SESUAI FILE CONTROLLER.PY ANDA ---
// Format: { PWM, D1, D2 }
const MotorPins nada_do   = {4, 36, 37};
const MotorPins nada_re   = {5, 34, 35};
const MotorPins nada_mi   = {6, 30, 31};
const MotorPins nada_fa   = {7, 32, 33};
const MotorPins nada_sol  = {8, 26, 27};
const MotorPins nada_la   = {9, 28, 29};
const MotorPins nada_si   = {10, 22, 23};
const MotorPins nada_do_hi= {11, 24, 25};

// Variabel kecepatan (0 - 255). 
// Di Python Anda tertulis write(1.0) yang berarti kecepatan penuh.
int speed = 255; 

void setup() {
  Serial.begin(9600);

  // Setup semua pin menjadi OUTPUT
  setupMotor(nada_do);
  setupMotor(nada_re);
  setupMotor(nada_mi);
  setupMotor(nada_fa);
  setupMotor(nada_sol);
  setupMotor(nada_la);
  setupMotor(nada_si);
  setupMotor(nada_do_hi);
}

void setupMotor(MotorPins m) {
  pinMode(m.en, OUTPUT);
  pinMode(m.in1, OUTPUT);
  pinMode(m.in2, OUTPUT);
  // Pastikan mati di awal
  stopMotor(m);
}

// Fungsi Memukul Angklung (Maju sebentar lalu diam)
void pukul(MotorPins m) {
  // Gerak Maju (Pukul)
  analogWrite(m.en, speed);    // Kecepatan
  digitalWrite(m.in1, HIGH);   // D1
  digitalWrite(m.in2, LOW);    // D2
  
  delay(150); // Waktu memukul (Sesuaikan agar pas bunyinya)

  // Tarik Kembali (Opsional: Aktifkan jika solenoid perlu ditarik balik)
  // digitalWrite(m.in1, LOW);
  // digitalWrite(m.in2, HIGH);
  // delay(100);

  // Matikan
  stopMotor(m);
}

void stopMotor(MotorPins m) {
  analogWrite(m.en, 0);
  digitalWrite(m.in1, LOW);
  digitalWrite(m.in2, LOW);
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();

    // Mapping perintah dari Python ke Motor yang sesuai
    switch (command) {
      case '1': pukul(nada_do); break;
      case '2': pukul(nada_re); break;
      case '3': pukul(nada_mi); break;
      case '4': pukul(nada_fa); break;
      case '5': pukul(nada_sol); break;
      case '6': pukul(nada_la); break;
      case '7': pukul(nada_si); break;
      case '8': pukul(nada_do_hi); break;
      // Tambahkan case 'f' jika Anda punya nada Fa# dan tahu pin-nya
    }
  }
}
