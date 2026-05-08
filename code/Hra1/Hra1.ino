#include <Wire.h>
#include <U8g2lib.h>

// =====================================================
// HRA 1 - NASTAVENI
// =====================================================

#define GAME_NAME "Hra 1"

// Tajny kod po dokonceni hry
#define SECRET_CODE "8AF7-93C2"

// Pocet kol
#define TOTAL_ROUNDS 5

// Jak dlouho zobrazit kod (v sekundach)
#define SHOW_CODE_TIME 15

// =====================================================

#define AW_ADDR 0x58
#define BUZZER 12
#define BUTTON 2

U8G2_SSD1309_128X64_NONAME0_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// -------- I2C --------
void writeReg(byte reg, byte val) {
  Wire.beginTransmission(AW_ADDR);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

byte readReg(byte reg) {
  Wire.beginTransmission(AW_ADDR);
  Wire.write(reg);
  Wire.endTransmission();

  Wire.requestFrom(AW_ADDR, 1);

  return Wire.read();
}

// -------- BUZZER --------
void buzzOn()  { digitalWrite(BUZZER, HIGH); }
void buzzOff() { digitalWrite(BUZZER, LOW); }

void soundOK() {

  buzzOn(); delay(100);
  buzzOff(); delay(100);

  buzzOn(); delay(100);
  buzzOff();
}

void soundWrong() {

  buzzOn(); delay(700);
  buzzOff();
}

// -------- AW --------
void setR(int pin) {

  writeReg(0x04, 0xFF);
  delay(1);

  writeReg(0x04, ~(1 << pin));
  delay(1);

  writeReg(0x00, ~(1 << pin));
  delay(1);
}

int detectL() {

  byte pb = readReg(0x01);

  for(int i=0;i<8;i++) {

    if(!(pb & (1<<i))) {
      return i;
    }
  }

  return -1;
}

// -------- DISPLAY --------
void drawCenter(const char* txt, int y) {

  int w = u8g2.getStrWidth(txt);
  int x = (128 - w) / 2;

  u8g2.drawStr(x, y, txt);
}

void showTask(int round, int L, int R) {

  u8g2.clearBuffer();

  // Nazev hry
  u8g2.setFont(u8g2_font_6x10_tf);
  drawCenter(GAME_NAME, 10);

  // Cislo kola
  char buf[20];
  sprintf(buf, "Kolo %d/%d", round + 1, TOTAL_ROUNDS);

  u8g2.drawStr(0, 22, buf);

  // Zadani
  u8g2.setFont(u8g2_font_ncenB14_tr);

  char task[20];
  sprintf(task, "L%d <-> P%d", L, R);

  drawCenter(task, 45);

  u8g2.sendBuffer();
}

void showMsg(const char* txt) {

  u8g2.clearBuffer();

  u8g2.setFont(u8g2_font_ncenB14_tr);

  drawCenter(txt, 38);

  u8g2.sendBuffer();
}

void showDone() {

  u8g2.clearBuffer();

  u8g2.setFont(u8g2_font_ncenB14_tr);
  drawCenter("HOTOVO!", 20);

  u8g2.setFont(u8g2_font_6x10_tf);
  drawCenter("TAJNY KOD:", 38);

  u8g2.setFont(u8g2_font_profont17_tr);
  drawCenter(SECRET_CODE, 58);

  u8g2.sendBuffer();
}

// -------- SETUP --------
void setup() {

  Serial.begin(115200);

  pinMode(BUZZER, OUTPUT);
  buzzOff();

  pinMode(BUTTON, INPUT);

  Wire.begin();

  delay(100);

  u8g2.begin();

  // PB input
  writeReg(0x05, 0xFF);

  randomSeed(analogRead(A0));
}

// -------- LOOP --------
void loop() {

  // ===== HRA =====

  for(int round=0; round<TOTAL_ROUNDS; round++) {

    int targetL = random(1,9);
    int targetR = random(1,9);

    setR(targetR - 1);

    showTask(round, targetL, targetR);

    while(true) {

      int d = detectL();

      if(d != -1) {

        if(d == targetL - 1) {

          showMsg("SPRAVNE!");

          soundOK();

          delay(600);

          break;

        } else {

          showMsg("SPATNE!");

          soundWrong();

          delay(800);

          showTask(round, targetL, targetR);
        }
      }

      delay(40);
    }
  }

  // ===== HOTOVO =====

  showDone();

  // Zobrazeni kodu
  delay(SHOW_CODE_TIME * 1000);

  // Restart pres tlacitko
  u8g2.clearBuffer();

  u8g2.setFont(u8g2_font_6x10_tf);

  drawCenter("STISKNI TLACITKO", 28);
  drawCenter("PRO NOVOU HRU", 42);

  u8g2.sendBuffer();

  while(digitalRead(BUTTON) == LOW) {
    delay(10);
  }

  delay(300);
}