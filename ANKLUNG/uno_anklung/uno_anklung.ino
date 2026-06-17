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
void nada_sol_bawah(int ketukan){   // kelipatan 500. 500 = 1 ketukan
  //Motor1
  analogWrite(motor1[0], 255); // Set speed motor dc 60% dari 255
  digitalWrite(motor1[1], HIGH);
  digitalWrite(motor1[2], LOW);
  delay(ketukan);
  analogWrite(motor1[0], 0); // motor dc diset ke 0
  //delay(50);
}

void nada_la_bawah(int ketukan){   // kelipatan 500. 500 = 1 ketukan
  // motor2
  analogWrite(motor2[0], 255); // Example: Set speed to approximately 60% of maximum
  digitalWrite(motor2[1], HIGH);
  digitalWrite(motor2[2], LOW);
  delay(ketukan);
  analogWrite(motor2[0], 0); // Example: Set speed to approximately 60% of maximum
  //delay(50);
}

void nada_si_bawah(int ketukan){   // kelipatan 500. 500 = 1 ketukan
  // motor3
  analogWrite(motor3[0], 255); // Example: Set speed to approximately 60% of maximum
  digitalWrite(motor3[1], HIGH);
  digitalWrite(motor3[2], LOW);
  delay(ketukan);
  analogWrite(motor3[0], 0); // Example: Set speed to approximately 60% of maximum
  //delay(50);
}

void nada_do(int ketukan){   // kelipatan 500. 500 = 1 ketukan
  // motor4
  analogWrite(motor4[0], 255); // Example: Set speed to approximately 60% of maximum
  digitalWrite(motor4[1], HIGH);
  digitalWrite(motor4[2], LOW);
  delay(ketukan);
  analogWrite(motor4[0], 0); // Example: Set speed to approximately 60% of maximum
  //delay(50);
}

void nada_re(int ketukan){   // kelipatan 500. 500 = 1 ketukan
   // motor5
  analogWrite(motor5[0], 255); // Example: Set speed to approximately 60% of maximum
  digitalWrite(motor5[1], HIGH);
  digitalWrite(motor5[2], LOW);
  delay(ketukan);
  analogWrite(motor5[0], 0); // Example: Set speed to approximately 60% of maximum
  //delay(50);
}

void nada_mi(int ketukan){   // kelipatan 500. 500 = 1 ketukan
  // motor6
  analogWrite(motor6[0], 255); // Example: Set speed to approximately 60% of maximum
  digitalWrite(motor6[1], HIGH);
  digitalWrite(motor6[2], LOW);
  delay(ketukan);
  analogWrite(motor6[0], 0); // Example: Set speed to approximately 60% of maximum
  //delay(50);
}

void nada_fa(int ketukan){   // kelipatan 500. 500 = 1 ketukan
  // motor7
  analogWrite(motor7[0], 150); // 70% dari maximum
  digitalWrite(motor7[1], HIGH);
  digitalWrite(motor7[2], LOW);
  delay(ketukan);
  analogWrite(motor7[0], 0); // Example: Set speed to approximately 60% of maximum
  //delay(50);
}

void nada_sol(int ketukan){   // kelipatan 500. 500 = 1 ketukan
  // motor8
  analogWrite(motor8[0], 255); // Example: Set speed to approximately 60% of maximum
  digitalWrite(motor8[1], HIGH);
  digitalWrite(motor8[2], LOW);
  delay(ketukan);
  analogWrite(motor8[0], 0); // Example: Set speed to approximately 60% of maximum
  //delay(50);
}

void nada_la(int ketukan){   // kelipatan 500. 500 = 1 ketukan
  // motor9
  analogWrite(motor9[0], 255); // Example: Set speed to approximately 60% of maximum
  digitalWrite(motor9[1], HIGH);
  digitalWrite(motor9[2], LOW);
  delay(ketukan);
  analogWrite(motor9[0], 0); // Example: Set speed to approximately 60% of maximum
  //delay(50);
}

void nada_si(int ketukan){   // kelipatan 500. 500 = 1 ketukan
  // motor10
  analogWrite(motor10[0], 255); // Example: Set speed to approximately 60% of maximum
  digitalWrite(motor10[1], HIGH);
  digitalWrite(motor10[2], LOW);
  delay(ketukan);
  analogWrite(motor10[0], 0); // Example: Set speed to approximately 60% of maximum
  //delay(50);
}

void nada_do_atas(int ketukan){   // kelipatan 500. 500 = 1 ketukan
  // motor11
  analogWrite(motor11[0], 255); // Example: Set speed to approximately 60% of maximum
  digitalWrite(motor11[1], HIGH);
  digitalWrite(motor11[2], LOW);
  delay(ketukan);
  analogWrite(motor11[0], 0); // Example: Set speed to approximately 60% of maximum
  //delay(50);
}

void ibu_kita_kartini(){
    nada_do(800); //i
    nada_re(600); //bu
    nada_mi(600); //ki
    nada_fa(600); //ta
    nada_sol(800);//kar
    nada_mi(600); //ti
    nada_do(600); //ni

  delay(400);

  nada_la(800); //pu
  nada_do_atas(400);  //tri
  nada_si(400); //se
  nada_la(800); //ja
  nada_sol(800);//ti

  delay(800);

  nada_fa(800); //pu
  nada_la(400); //tri
  nada_sol(600);//in
  nada_fa(600); //do
  nada_mi(1000);//ne
  nada_do(800); //sia
  nada_re(800); //ha
  nada_fa(400); //rum
  nada_mi(600); //na
  nada_re(600); //ma
  nada_do(800); //nya

  delay(800);

  nada_do(800); //i
  nada_re(600); //bu
  nada_mi(600); //ki
  nada_fa(600); //ta
  nada_sol(800);//kar
  nada_mi(600); //ti
  nada_do(600); //ni

  delay(400);

  nada_la(800); //pen
  nada_do_atas(400); //de
  nada_si(400); //kar
  nada_la(800); //bang
  nada_sol(800);//sa

  delay(800);

  nada_fa(800); //pen
  nada_la(400); //de
  nada_sol(600);//kar
  nada_fa(600); //ka
  nada_mi(1000);//um
  nada_do(800); //nya
  nada_re(800); //un
  nada_fa(400); //tuk
  nada_mi(600); //mer
  nada_re(600); //de
  nada_do(800); //ka

  delay(800);

  nada_fa(800); //wa
  nada_mi(600); //hai
  nada_fa(400); //i
  nada_la(600); //bu
  nada_sol(400);//ki
  nada_la(400); //ta
  nada_sol(600);//kar
  nada_mi(400); //ti
  nada_do(600); //ni
  nada_mi(600); //pu
  nada_re(600); //tri
  nada_mi(600); //yang
  nada_fa(600); //mu
  nada_sol(600);//li
  nada_mi(1000);//a

  delay(500);

  nada_fa(800); //sung
  nada_mi(600); //guh
  nada_fa(400); //be
  nada_la(600); //sar
  nada_sol(400);//ci
  nada_la(400); //ta
  nada_sol(600);//ci
  nada_mi(400); //ta
  nada_do(600); //nya
  nada_mi(600); //ba
  nada_re(800); //gi
  nada_fa(400); //in
  nada_si_bawah(800); //do
  nada_re(600); //ne
  nada_do(1000);//sia

}


void indonesia_pusaka(){
  nada_sol_bawah(500);//in
  nada_do(500);//do
  nada_mi(1250);//ne
  nada_do(400);//sia
  nada_sol_bawah(500);//ta 
  nada_do(500);//nah
  nada_mi(500);//A
  nada_la(500);//ir
  nada_sol(1250);//Be
  nada_mi(800);//Ta

  delay(250);

  nada_do(500);//pu
  delay(100);
  nada_do(500);//sa
  delay(100);
  nada_do(1500);//ka
  nada_si_bawah(400);//A
  nada_do(500);//ba
  nada_si_bawah(500);//di
  nada_do(500);//nan
  nada_mi(500);//ja
  nada_re(1500);//ya

  delay(1000);

  nada_sol_bawah(500);//in
  nada_do(500);//do
  nada_mi(1250);//ne
  nada_do(400);//sia
  nada_sol_bawah(400);//se
  nada_do(500);//jak
  delay(100);
  nada_do(500);//du
  nada_si_bawah(500);//lu
  nada_la_bawah(1250);//ka
  nada_fa(800);//la

  nada_re(500);//sla
  nada_si_bawah(500);//lu
  nada_do(1250);//di
  nada_sol(500);//pu
  nada_fa(500);//ja
  nada_sol(500);//pu
  nada_fa(500);//ja
  nada_si_bawah(500);//bang
  nada_do(1250);//sa

  delay(1000);

  nada_sol(500);//di
  delay(100);
  nada_sol(500);//sa
  delay(100);
  nada_sol(1500);//na
  nada_la(500);//tem
  nada_sol(500);//pat
  nada_fa(500);//la
  nada_re(500);//hir
  nada_si_bawah(500);//be
  nada_sol_bawah(1500);//ta

  delay(500);

  nada_mi(500);//di
  delay(100);
  nada_mi(800);//bu
  delay(100);
  nada_mi(1000);//ai
  nada_fa(500);//di
  nada_mi(500);//be
  nada_re(500);//sar
  nada_do(800);//kan
  nada_si_bawah(500);//bun
  nada_la_bawah(1500);//da

  delay(500);

  nada_la_bawah(500);//tem
  nada_si_bawah(500);//pat
  nada_do(1000);//ber
  nada_si_bawah(500);//lin
  nada_do(800);//dung
  nada_re(400);//di
  nada_mi(500);//ha
  nada_fa(500);//ri
  nada_la(1500);//tu
  nada_sol(800);//a
  nada_sol_bawah(500);//sam
  nada_do(500);//pai
  nada_mi(1000);//a
  nada_sol(600);//khir
  nada_fa(600);//me
  nada_sol(500);//nu
  nada_fa(500);//tup
  nada_si_bawah(500);//ma
  nada_do(2000);//ta~

  delay(1000);
}

void halo_halo_bandung(){
  nada_sol_bawah(600);//ha
  nada_mi(1200);  //lo
  nada_re(500);   //ha
  nada_si_bawah(500);//lo
  nada_re(700);   //ban
  nada_do(1000);   //dung

  nada_sol_bawah(300);//i
  nada_la_bawah(300); //bu
  nada_si_bawah(300); //ko
  nada_do(700);   //ta
  nada_si_bawah(500); //pe
  nada_la_bawah(500); //ri
  nada_sol_bawah(700);//a
  nada_si_bawah(1000); //ngan

  delay(600);

  nada_sol_bawah(600);  //ha
  nada_fa(1200);  //lo
  nada_mi(500);   //ha
  nada_re(400);   //lo
  nada_mi(700);   //ban
  nada_re(1000);  //dung

  delay(200);

  nada_re(300);   //ko
  nada_do(300);   //ta
  nada_si_bawah(700); //ke
  nada_re(500);   //nang
  nada_sol(500);  //ke
  nada_la(700);   //nang
  nada_mi(1000);  //ngan

  delay(600);
  
  nada_sol_bawah(600);  //su
  nada_mi(1200);  //dah
  nada_re(500);  //la
  nada_si_bawah(500);  //ma
  nada_re(700);  //be
  nada_do(1000);  //ta

  delay(100);

  nada_sol_bawah(300); //ti
  nada_la_bawah(300);  //dak
  nada_si_bawah(300);  //ber
  nada_do(700);  //jum
  nada_mi(500);  //pa
  nada_fa(700);  //de
  nada_mi(700);  //ngan
  nada_la_bawah(1000);  //kau

  delay(600);

  nada_la_bawah(500);  //se
  nada_si_bawah(400);  //ka
  nada_do(800);  //rang
  nada_si_bawah(300); //te
  nada_re(300);  //lah
  nada_do(300);  //men
  nada_si_bawah(300);  //ja
  nada_la_bawah(300);  //di
  nada_sol_bawah(300); //la
  nada_la_bawah(300);  //u
  nada_sol_bawah(300); //tan
  nada_do(300);  //a
  nada_mi(300);  //pi

  delay(100);
  
  nada_mi(300);  //ma
  nada_fa(300);  //ri
  nada_mi(400);  //bung
  nada_re(300);  //re
  nada_re(300);  //but
  nada_la_bawah(500);  //kem
  nada_si_bawah(500);  //ba
  nada_do(1000);  //li
}


void padamu_negeri(){
  nada_do(800); //pa
  nada_fa(800); //da
  nada_re(600); //mu
  nada_do(900); //ne
  nada_la_bawah(1000);//gri
  delay(300); 
  nada_do(1000); //ka
  delay(150);
  nada_do(600); //mi
  nada_fa(1000); //ber
  nada_sol(600);  //jan
  nada_la(1200); //ji

  delay(500);

  nada_si(800); //pa
  nada_do_atas(800);  //da
  delay(150); 
  nada_do_atas(600);  //mu
  nada_la(900); //ne
  nada_fa(1000); //gri
  delay(300);
  nada_mi(800); //ka
  nada_fa(600); //mi
  nada_sol(1000);  //ber
  nada_la(600); //bak
  nada_sol(1200);  //ti

  delay(500);

  nada_do(800); //pa
  nada_fa(800); //da
  nada_re(600); //mu
  nada_do(900); //ne
  nada_la_bawah(1000);//gri
  delay(300); 
  nada_do(1300); //ka
  delay(150);
  nada_do(600); //mi
  nada_fa(1000); //me
  nada_sol(600);  //ngab
  nada_la(1200); //di

  delay(500);
  
  nada_si(800); //ba
  nada_do_atas(800);  //gi
  delay(150); 
  nada_do_atas(600);  //mu
  nada_la(900); //ne
  nada_fa(1000); //gri
  delay(300);

  nada_sol(900);  //ji
  nada_la(900);   //wa
  nada_si(900);   //ra
  nada_la(1500);  //ga
  nada_sol(1500); //ka
  nada_fa(1500);  //mi

  delay(1000);
}

void apuse(){
  nada_sol_bawah(500); //a
  nada_do(500); //pu
  nada_mi(1000); //se
  nada_re(500);  //ko
  nada_mi(500);  //kon
  nada_re(400); //da
  nada_do(1000);  //o
  delay(300);
  nada_sol_bawah(500);  //ya
  nada_do(500); //ra
  nada_mi(1000); //be
  delay(100);
  nada_mi(300); //so
  nada_re(300); //ren
  nada_mi(300); //do
  nada_fa(300); //re
  nada_re(1000);  //ri

  delay(500);

  nada_sol_bawah(500);  //wuf
  nada_do(500); //le
  nada_re(1000);  //so
  nada_fa(500); //ba
  nada_sol(500);  //ni
  nada_fa(500); //ne
  nada_mi(1000); //ma
  nada_re(500); //ba
  nada_mi(500); //ki
  nada_re(400); //pa
  nada_do(1000);  //se

  delay(500);

  nada_sol_bawah(500); //a
  nada_do(500); //pu
  nada_mi(1000); //se
  nada_re(500);  //ko
  nada_mi(500);  //kon
  nada_re(400); //da
  nada_do(1000);  //o
  delay(300);
  nada_sol_bawah(500);  //ya
  nada_do(500); //ra
  nada_mi(1000); //be
  delay(100);
  nada_mi(300); //so
  nada_re(300); //ren
  nada_mi(300); //do
  nada_fa(300); //re
  nada_re(1000);  //ri

  delay(500);

  nada_sol_bawah(500);  //wuf
  nada_do(500); //len
  nada_re(1000);  //so
  nada_fa(500); //ba
  nada_sol(500);  //ni
  nada_fa(500); //ne
  nada_mi(1000); //ma
  nada_re(500); //ba
  nada_mi(500); //ki
  nada_re(400); //pa
  nada_do(1000);  //se

  delay(500);

  nada_sol_bawah(500);  //a
  nada_do(500);  //ra
  nada_fa(500);  //fa
  nada_mi(1500);  //be
  delay(500);
  nada_sol_bawah(500);//as
  nada_si_bawah(500);  //wa
  nada_re(500);  //rak
  nada_do(1500);  //wa

  delay(500);

  nada_sol_bawah(500);  //a
  nada_do(500);  //ra
  nada_fa(500);  //fa
  nada_mi(1500);  //be
  delay(500);
  nada_sol_bawah(500);//as
  nada_si_bawah(500);  //wa
  nada_re(500);  //rak
  nada_do(1500);  //wa

  delay(1000);
}

void manuk_dadali(){
  
  nada_sol(300);//me
  nada_mi(300);//sat
  nada_fa(400);//nga
  nada_sol(300);//pung
  nada_si(300);//lu
  nada_do_atas(300);//hur
  delay(300);
  nada_si(300);//ja
  nada_do_atas(300);//uh
  nada_mi(300);//di
  nada_fa(300);//a
  nada_sol(300);//wang
  delay(100);
  nada_sol(500);//a
  delay(100);
  nada_sol(500);//wang

  delay(500);

  nada_sol(300);//me
  nada_mi(300);//ber
  nada_fa(400);//keun
  nada_sol(400);//jan
  nada_si(400);//jang
  nada_do_atas(300);//na
  delay(300);
  nada_si(300);//bang
  nada_do_atas(300);//un
  nada_mi(300);//ta
  nada_fa(300);//ya
  nada_sol(300);//ka
  nada_fa(500);//ring
  delay(100);
  nada_fa(500);//rang

  delay(500);

  nada_sol(400);//su
  nada_fa(400);//ku
  nada_mi(400);//na
  nada_do(500);//rang
  nada_si_bawah(400);//ga
  nada_do(400);//os
  nada_mi(500);//reu
  nada_fa(500);//jeung
  nada_sol(400);//pa
  nada_do(400);//ma
  nada_mi(400);//tuk
  nada_fa(400);//na
  delay(100);
  nada_fa(400);//nge
  delay(100);
  nada_fa(400);//luk

  delay(500);

  nada_sol(300);//nga
  nada_fa(400);//pak
  nada_mi(300);//me
  nada_do(400);//ga
  nada_si_bawah(400);//ba
  nada_do(400);//ri
  nada_mi(400);//hi
  nada_fa(400);//ber
  nada_sol(400);//na
  nada_do(400);//ta
  nada_mi(400);//rik
  nada_do(500);//nyu
  delay(100);
  nada_do(500);//ru
  delay(100);
  nada_do(500);//wuk

  delay(800);

  nada_sol(300);//sa
  nada_mi(300);//ha
  nada_fa(400);//a
  nada_sol(300);//nu
  nada_si(300);//bi
  nada_do_atas(300);//sa
  delay(300);
  nada_si(300);//nyu
  nada_do_atas(300);//sul
  nada_mi(300);//ka
  nada_fa(300);//na
  nada_sol(300);//tan
  delay(100);
  nada_sol(300);//dang
  delay(100);
  nada_sol(500);//na

  delay(300);

  nada_sol(300);//tan
  nada_mi(300);//dang
  nada_fa(400);//jeung
  nada_sol(400);//per
  nada_si(400);//ten
  nada_do_atas(300);//tang
  delay(300);
  nada_si(300);//ta
  nada_do_atas(300);//ya
  nada_mi(300);//ban
  nada_fa(300);//ding
  nada_sol(300);//an
  nada_fa(500);//na
  delay(100);
  nada_fa(500);//na

  delay(500);

  nada_sol(300);//di
  nada_fa(300);//pi
  nada_mi(300);//ka
  nada_do(500);//gim
  nada_si_bawah(400);//bir
  nada_do(300);//di
  nada_mi(400);//pi
  nada_fa(400);//ka
  nada_sol(300);//se
  nada_do(400);//rab
  nada_mi(400);//ku
  nada_fa(300);//ta
  delay(100);
  nada_fa(300);//tang
  delay(100);
  nada_fa(300);//ga

  delay(500);

  nada_sol(400);//ta
  nada_fa(400);//ya
  nada_mi(400);//ka
  nada_do(400);//rem
  nada_si_bawah(400);//pan
  nada_do(400);//ka
  nada_mi(400);//si
  nada_fa(400);//eun
  nada_sol(400);//le
  nada_do(400);//ber
  nada_mi(400);//wa
  nada_do(400);//wa
  delay(100);
  nada_do(400);//nen
  delay(100);
  nada_do(400);//na

  delay(500);

  nada_do(500);//ma
  nada_fa(500);//nuk
  nada_sol(500);//da
  nada_la(500);//da
  nada_fa(500);//li
  nada_la(800);//i

  delay(300);

  nada_la(500);//ma
  nada_fa(500);//nuk
  nada_sol(500);//pang
  nada_la(500);//ga
  delay(100);
  nada_la(500);//gah
  delay(100);
  nada_la(500);//na

  delay(500);

  nada_do_atas(500);//per
  nada_si(500);//lem
  nada_la(500);//bang
  nada_sol(500);//sak
  nada_mi(500);//ti
  nada_sol(800);//i

  delay(300);

  nada_la(500);//in
  nada_mi(500);//do
  nada_la(500);//ne
  nada_sol(500);//sia
  delay(100);
  nada_sol(500);//ja
  delay(100);
  nada_sol(500);//ya

  delay(500);

  nada_do(500);//ma
  nada_fa(500);//nuk
  nada_sol(500);//da
  nada_la(500);//da
  nada_fa(500);//li
  nada_la(800);//i

  delay(300);

  nada_la(500);//pang
  nada_fa(500);;//ka
  nada_sol(500);//kon
  nada_la(500);//ca
  delay(100);
  nada_la(500);//ra
  delay(100);
  nada_la(500);//na
  
  delay(300);

  nada_la(500);//re
  nada_si(500);//sep
  nada_do_atas(500);//nga
  nada_re(500);//hi
  nada_si(500);//ji
  nada_sol(800);//i

  delay(500);

  nada_la(500);//ru
  nada_si(500);//kun
  nada_re(500);//sa
  nada_do_atas(500);//ka
  delay(100);
  nada_do_atas(500);//beh
  delay(100);
  nada_do_atas(500);//na
  
  delay(500);

  nada_sol(300);//hi
  nada_mi(400);//rup
  nada_fa(300);//sa
  nada_sol(300);//u
  nada_si(300);//yun
  nada_do_atas(300);//nan
  delay(300);
  nada_si(400);//ta
  nada_do_atas(400);//ra
  nada_mi(400);//pa
  nada_fa(400);//hi
  nada_sol(400);//ri
  delay(100);
  nada_sol(500);//hi
  delay(100);
  nada_sol(500);//ri

  delay(500);

  nada_sol(300);//si
  nada_mi(400);//lih
  nada_fa(300);//pi
  nada_sol(400);//ka
  nada_si(400);//nya
  nada_do_atas(300);//ah
  nada_si(500);//teu
  nada_do_atas(400);//ing
  nada_mi(400);//gis
  nada_fa(400);//be
  nada_sol(400);//la
  nada_fa(400);//pa
  delay(100);
  nada_fa(500);//ti

  delay(500);

  nada_sol(400);//ma
  nada_fa(400);//nuk
  nada_mi(400);//da
  nada_do(500);//da
  nada_si_bawah(500);//li
  nada_do(400);//ngan
  nada_mi(400);//dung
  nada_fa(400);//si
  nada_sol(300);//lo
  nada_do(300);//ka
  nada_mi(300);//si
  nada_fa(300);//na
  delay(100);
  nada_fa(300);//tri
  delay(100);
  nada_fa(500);//a

  delay(500);

  nada_sol(400);//keur
  nada_fa(400);//sa
  nada_mi(400);//kum
  nada_si_bawah(400);//na
  nada_do(400);//bang
  nada_mi(400);//sa
  nada_fa(400);//di
  nada_sol(400);//na
  nada_do(400);//ga
  nada_mi(400);//ra
  nada_do(400);//in
  delay(100);
  nada_do(400);//ne
  delay(100);
  nada_do(1000);//sia
}


void (*playsong[])() = {halo_halo_bandung, indonesia_pusaka, ibu_kita_kartini,manuk_dadali,padamu_negeri};


void autoplay(int index){
   playsong[index]();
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
   
   
    if (cmd >= 1 && cmd <=14){
       Serial.print("ESP Kirim: ");
       Serial.println(cmd);
      playFromESP(cmd);
    }

     if (cmd >= 15 && cmd <=20){
      ibu_kita_kartini();
     }
    
  }
}
