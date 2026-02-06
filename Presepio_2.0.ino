#include <DFPlayerMini_Fast.h>
#include <SoftwareSerial.h>
#include "Presepio.h"

void sfumaLuce(int pin, int s, int startVal, int endVal, int velocita = 1) ;
// Tabella pre-calcolata con correzione Gamma (256 valori)
const byte gammaTable[] PROGMEM = {
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1,
  1, 1, 1, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4,
  5, 5, 5, 5, 6, 6, 6, 7, 7, 7, 8, 8, 8, 9, 9, 10,
  10, 11, 11, 12, 12, 13, 13, 14, 14, 15, 15, 16, 17, 17, 18, 18,
  19, 20, 20, 21, 22, 22, 23, 24, 25, 25, 26, 27, 28, 29, 30, 30,
  31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46,
  47, 48, 50, 51, 52, 53, 54, 56, 57, 58, 60, 61, 62, 64, 65, 67,
  68, 70, 71, 73, 74, 76, 77, 79, 81, 82, 84, 86, 87, 89, 91, 93,
  94, 96, 98, 100, 102, 104, 106, 108, 110, 112, 114, 116, 118, 120, 122, 124,
  126, 128, 131, 133, 135, 137, 140, 142, 144, 147, 149, 152, 154, 157, 159, 162,
  165, 167, 170, 173, 175, 178, 181, 184, 187, 190, 193, 196, 199, 202, 205, 208,
  211, 214, 217, 220, 223, 227, 230, 233, 237, 240, 244, 247, 251, 254, 255, 255,
  255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, // Riempimento di sicurezza
  255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
  255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
  255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255
};
SoftwareSerial mySerial(4,2); 
DFPlayerMini_Fast DF;

// Definizione dei pin
const int pinBlu = 3;
const int pinGialle = 6;
const int pinBianche = 9;
//const int pinRosse = 10;
const int pinStelle = 11;
const int pinCase = 5;

int step = 0;

unsigned long precMillis = 0;
unsigned long precstarMillis = 0;
int intervalloAttuale = 40; // Parte con l'alba (veloce)

FASI FasiGiorno = ALBA;
//int TimerSequenza = (DURATA_ALBA*DELTA_VALUE)/DELAY_VALUE;

void setup() {
  delay(1000);

  pinMode(pinBlu, OUTPUT);
//  pinMode(pinRosse, OUTPUT);
  pinMode(pinBianche, OUTPUT);
  pinMode(pinGialle, OUTPUT);
  pinMode(pinStelle, OUTPUT);
  pinMode(pinCase, OUTPUT);

  delay(1000);
  Serial.begin(9600);
  mySerial.begin(9600);

 if (!DF.begin(mySerial, false, 1000)) {  //Use serial to communicate with mp3.
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1.Please recheck the connection!"));
    Serial.println(F("2.Please insert the SD card!"));
    while(true){
      delay(0); // Code to compatible with ESP8266 watch dog.
    }
  }
  delay(100);
  DF.reset();
  delay(100);

  Serial.println(F("DFPlayer Mini online."));
  DF.setTimeout(100);
  delay(3000);
  Serial.print("Numero di tracce ");
  Serial.println(DF.numSdTracks());
  Serial.print("Versione ");
  Serial.println(DF.currentVersion());
  delay(100);
  DF.volume(25);
  delay(100);
  DF.EQSelect(3);
  delay(100);
  DF.play(1);
  delay(500);
  analogWrite(pinBlu, 0);
  analogWrite(pinBianche, 0);
  analogWrite(pinGialle, 0);
}

FASI oldFasi = END_FASI;
bool toggleStelle = false;

void loop() {

  if(oldFasi != FasiGiorno)
  {
    Serial.println(fasi[FasiGiorno]);
    oldFasi = FasiGiorno;
  }

  unsigned long currMillis = millis();
  if (currMillis - precstarMillis >= BLINK_STELLE) {
    precstarMillis = currMillis;
    toggleStelle = !toggleStelle;
    switch(FasiGiorno)
    {  
      case ALBA:
      if(toggleStelle)
        analogWrite(pinStelle, 60);
      else
        analogWrite(pinStelle, 10);
      break;

      case GIORNO:
      analogWrite(pinStelle, 0);
      break;

      case SERA:
      if(toggleStelle)
        analogWrite(pinStelle, 100);
      else
        analogWrite(pinStelle, 20);
      break;

      case NOTTE:
      if(toggleStelle)
        analogWrite(pinStelle, 200);
      else
        analogWrite(pinStelle, 120);
      break;
    }
  }
  if (currMillis - precMillis >= intervalloAttuale) {
    precMillis = currMillis; 

    switch(FasiGiorno)
    {  
      case ALBA:
      intervalloAttuale = 40; // Veloce
      // Giallo sale, Notte scende
      // Gialle salgono a velocità normale (moltiplicatore 1)
      sfumaLuce(pinGialle, step, LUCE_OFF, GIALLE_END_ALBA, 2);
      //scriviLuce(pinGialle, step, 1, false);
      sfumaLuce(pinBianche, step, LUCE_OFF, BIANCHE_END_ALBA, 1);
    
      // Blu scendono a velocità DOPPIA (moltiplicatore 2)
      sfumaLuce(pinBlu, step, BLU_START_ALBA, LUCE_OFF, 2);
      //scriviLuce(pinBlu, step, 2, true);
      analogWrite(pinCase, 0);

      if (++step > 255) { step = 0; FasiGiorno = GIORNO; }
      break;

      case GIORNO:
      intervalloAttuale = 120; // Lento
      analogWrite(pinStelle, 0);
      // Qui il Giallo è già fisso al massimo
      sfumaLuce(pinGialle, step, GIALLE_END_ALBA, LUCE_OFF, 2);
      // Bianche salgono a velocità doppia (moltiplicatore 2)
      sfumaLuce(pinBianche, step, BIANCHE_END_ALBA, BIANCHE_END_GIORNO, 2);
      //scriviLuce(pinBianche, step, 2, false);
      if (++step > 255) {
        step = 0;
        FasiGiorno = SERA; 
      }
      break;

      case SERA:
      intervalloAttuale = 40; // Veloce
      // Giallo scende, Rosso sale (fuoco/tramonto)
      // Gialle scendono a velocità doppia (moltiplicatore 2)
      sfumaLuce(pinGialle, step, LUCE_OFF, GIALLE_END_SERA, 2);
      //scriviLuce(pinGialle, step, 2, true);
      // Bianche scendono a velocità normale (moltiplicatore 1)
      sfumaLuce(pinBianche, step, BIANCHE_END_GIORNO, BIANCHE_END_SERA, 2);
      //scriviLuce(pinBianche, step, 1, true);
    
      // Blu salgono a velocità normale (moltiplicatore 1)
      sfumaLuce(pinBlu, step, LUCE_OFF, BLU_END_SERA, 1);

      analogWrite(pinCase, 80);
      if (++step > 255) { step = 0; FasiGiorno = NOTTE; }
      break;

      case NOTTE:
      intervalloAttuale = 120; // Lento
      // Rosso scende, Blu (Notte) sale
      // Bianche scendono a velocità doppia (moltiplicatore 2)
      sfumaLuce(pinBianche, step, BIANCHE_END_SERA, LUCE_OFF, 1);
      sfumaLuce(pinGialle, step, GIALLE_END_SERA, LUCE_OFF, 4);
      //scriviLuce(pinBianche, step, 2, true);
    
      // Blu salgono a velocità normale (moltiplicatore 1)
      sfumaLuce(pinBlu, step, BLU_END_SERA, BLU_START_ALBA, 2);
      //scriviLuce(pinBlu, step, 1, false);
      analogWrite(pinCase, 255);
      if (++step > 255) { step = 0; FasiGiorno = ALBA; }
      break;
    }
  }

  bool p = DF.isPlaying();
  delay(10);
  if(!p)
  {
    //Serial.print("Fine canzone ");
    Serial.println(DF.currentSdTrack());
    delay(100);
    DF.playNext();
    delay(100);
  }
}

/**
 * @param pin           Il pin PWM (5, 6, 9...)
 * @param s             Lo step attuale (0-255)
 * @param moltiplicatore Quanto velocemente deve muoversi (1 = normale, 2 = doppio...)
 * @param inverso       false = sale (0->255), true = scende (255->0)
 */
void scriviLuce(int pin, int s, int moltiplicatore, bool inverso) {
  // Calcoliamo l'indice applicando la velocità
  int indice = s * moltiplicatore;
  
  // Applichiamo la direzione (salita o discesa)
  if (inverso) {
    indice = 255 - indice;
  }
  
  // Protezione totale: rimaniamo tra 0 e 255
  indice = constrain(indice, 0, 255);
  
  // Leggiamo dalla tabella Gamma e scriviamo sul pin
  byte valoreFinale = pgm_read_byte(&gammaTable[indice]);
  analogWrite(pin, valoreFinale);
}

/**
 * @param pin        Il pin PWM
 * @param s          Lo step attuale della fase (0-255)
 * @param startVal   Luminosità di partenza (0-255)
 * @param endVal     Luminosità di arrivo (0-255)
 * @param velocita   Velocita del cambiamento
 */
void sfumaLuce(int pin, int s, int startVal, int endVal, int velocita = 1) 
{
  // Moltiplichiamo lo step per la velocità
  // Se velocita è 2, arriveremo a destinazione quando lo step è a 127
  int stepAccelerato = constrain(s * velocita, 0, 255);
  
  int indiceMappato = map(stepAccelerato, 0, 255, startVal, endVal);
  
  byte valoreFinale = pgm_read_byte(&gammaTable[indiceMappato]);
  analogWrite(pin, valoreFinale);
}