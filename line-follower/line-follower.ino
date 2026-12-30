/*
  Vonalkövető autó – ATtiny45, 3 LDR szenzor, 2 motor (NPN tranzisztoron át)

  KÁBELEZÉS (a Tinkercad képről):
    5. láb  PB0 (D0)  -> ellenállás -> T1 (bal tranzisztor)  -> ALSÓ motor
    6. láb  PB1 (D1)  -> ellenállás -> T2 (jobb tranzisztor) -> FELSŐ motor
    7. láb  PB2 (A1)  <- 1. LDR (bal szenzor,    lila vezeték)
    2. láb  PB3 (A3)  <- 2. LDR (középső szenzor, világoskék vezeték)
    3. láb  PB4 (A2)  <- 3. LDR (jobb szenzor,   kék vezeték)
    8. láb  VCC -> + sín | 4. láb GND -> - sín | 1. láb RESET: üres

  Az NPN tranzisztor kapcsolja a motort: HIGH = a motor forog, LOW = áll.
*/

// ---------- SZENZOROK ----------
const int SENS_BAL   = A1;   // PB2, 7. láb
const int SENS_KOZEP = A3;   // PB3, 2. láb
const int SENS_JOBB  = A2;   // PB4, 3. láb

// ---------- MOTOROK ----------
// Ha az autó a vonaltól ELFORDUL, cseréld meg ezt a két számot (0 <-> 1)
const int MOTOR_BAL  = 0;    // PB0, 5. láb -> T1 -> alsó motor
const int MOTOR_JOBB = 1;    // PB1, 6. láb -> T2 -> felső motor

// ---------- BEÁLLÍTÁSOK ----------
const int  KUSZOB      = 512;   // 0..1023, a fekete vonal és a padló értéke közé állítsd
const bool VONAL_SOTET = true;  // true: sötét vonal világos padlón, false: fordítva

// 0 = egyenesen, 1 = balra, 2 = jobbra
int utolsoIrany = 0;

// Igaz, ha a szenzor a vonal felett van
bool vonalon(int szenzor) {
  int ertek = analogRead(szenzor);
  if (VONAL_SOTET) {
    return ertek < KUSZOB;    // sötét vonal = kisebb érték
  }
  return ertek >= KUSZOB;
}

// Balra fordulásnál a bal motor áll, jobbra fordulásnál a jobb motor áll
void hajtas(int irany) {
  digitalWrite(MOTOR_BAL,  (irany == 1) ? LOW : HIGH);
  digitalWrite(MOTOR_JOBB, (irany == 2) ? LOW : HIGH);
}

void setup() {
  pinMode(MOTOR_BAL, OUTPUT);
  pinMode(MOTOR_JOBB, OUTPUT);
  digitalWrite(MOTOR_BAL, LOW);
  digitalWrite(MOTOR_JOBB, LOW);
  // A szenzor lábakhoz (A1, A2, A3) nem kell pinMode
}

void loop() {
  bool bal   = vonalon(SENS_BAL);
  bool kozep = vonalon(SENS_KOZEP);
  bool jobb  = vonalon(SENS_JOBB);

  if (bal && !jobb) {
    utolsoIrany = 1;                    // a vonal balra van -> balra fordul
  } else if (jobb && !bal) {
    utolsoIrany = 2;                    // a vonal jobbra van -> jobbra fordul
  } else if (kozep || (bal && jobb)) {
    utolsoIrany = 0;                    // középen van (vagy kereszteződés) -> egyenesen
  }
  // Ha egyik szenzor sem látja a vonalat, marad az utolsó irány,
  // így az autó ugyanarra fordulva keresi vissza a vonalat.

  hajtas(utolsoIrany);
  delay(10);
}
