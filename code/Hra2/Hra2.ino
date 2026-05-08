#include <Wire.h>
#include <U8g2lib.h>

// =====================================================
// NASTAVENÍ HRY
// =====================================================

#define GAME_NAME "Propoj spravne vystupy"

// Tajny kod po dokonceni hry
#define SECRET_CODE "F0A8-E47A"

// Jak dlouho zobrazit kod (v sekundach)
#define SHOW_CODE_TIME 15

// Definice propojení (Leva, Prava)
const int CONNECTIONS[][2] = {
  {1, 4},
  {3, 7}
};

const int CONNECTION_COUNT = sizeof(CONNECTIONS) / sizeof(CONNECTIONS[0]);

// =====================================================

#define AW_ADDR 0x58
#define BUZZER 12
#define BUTTON 2

// TADY BYLA CHYBA - U8X8_PIN_NONE musí být velkými písmeny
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

// -------- AW (Hardware logika) --------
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
  for(int i=0; i<8; i++) {
    if(!(pb & (1 << i))) return i;
  }
  return -1;
}

// -------- DISPLAY --------
void drawCenter(const char* txt, int y) {
  int w = u8g2.getStrWidth(txt);
  int x = (128 - w) / 2;
  u8g2.drawStr(x, y, txt);
}

void showProgress(int correctCount) {
  u8g2.clearBuffer();
  
  u8g2.setFont(u8g2_font_6x10_tf);
  drawCenter(GAME_NAME, 12);
  
  u8g2.setFont(u8g2_font_profont12_tr);
  
  for(int i = 0; i < CONNECTION_COUNT; i++) {
    char buf[20];
    if (i < correctCount) {
      sprintf(buf, "%d. SPRAVNE", i + 1);
    } else {
      sprintf(buf, "%d. --------", i + 1);
    }
    u8g2.drawStr(30, 30 + (i * 14), buf);
  }
  
  u8g2.sendBuffer();
}

void showDone() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB14_tr);
  drawCenter("SECRET", 25);
  
  u8g2.setFont(u8g2_font_6x10_tf);
  drawCenter("KOD:", 40);
  
  u8g2.setFont(u8g2_font_profont17_tr);
  drawCenter(SECRET_CODE, 58);
  u8g2.sendBuffer();
}

// -------- LOGIKA PROPOJENÍ --------
bool checkConnection(int L, int R) {
  setR(R - 1);
  delay(20);
  int detected = detectL();
  return (detected == (L - 1));
}

// -------- SETUP --------
void setup() {
  pinMode(BUZZER, OUTPUT);
  buzzOff();
  pinMode(BUTTON, INPUT);
  Wire.begin();
  u8g2.begin();
  writeReg(0x05, 0xFF); // PB input
}

// -------- LOOP --------
void loop() {
  int currentCorrect = 0;

  for(int i=0; i<CONNECTION_COUNT; i++) {
    if(checkConnection(CONNECTIONS[i][0], CONNECTIONS[i][1])) {
      currentCorrect++;
    } else {
      break; 
    }
  }

  showProgress(currentCorrect);

  if(currentCorrect == CONNECTION_COUNT) {
    soundOK();
    showDone();
    delay(SHOW_CODE_TIME * 1000);

    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_6x10_tf);
    drawCenter("STISKNI TLACITKO", 35);
    u8g2.sendBuffer();

    while(digitalRead(BUTTON) == LOW) { delay(10); }
    delay(300);
  }

  delay(300);
}