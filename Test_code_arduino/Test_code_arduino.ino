/*
  Test_code_arduino.ino
  Code de test de la carte pilote v2 du workshop PCB Robopoly.

  Ce que fait le programme :
  * Au démarrage : rouge, vert puis bleu sur toutes les LED. Si les couleurs
    affichées ne sont pas dans cet ordre, l'ordre des couleurs (GRB) est faux.
  * Chaque appui sur le bouton SW1 passe au mode suivant :
      0 : test des couleurs (rouge, vert, bleu, blanc, une couleur par seconde)
      1 : arc en ciel
      2 : chenillard (un point lumineux parcourt la LED D1 puis la bande)
      3 : respiration (la lumière monte et descend doucement)
      4 : éteint
  * Avec l'Arduino Nano, le moniteur série (9600 bauds) affiche le mode en cours.

  Câblage avec l'Arduino Nano (voir CLAUDE.md, section « Carte pilote v2 ») :
  * GND du Nano  vers la broche 4 du support U1 (masse commune, toujours)
  * D6 du Nano   vers la broche 5 du support U1 (données LED)
  * D2 du Nano   vers la broche 2 du support U1 (bouton)
  * 5V du Nano   vers la broche 8 du support U1, SEULEMENT si le jack est débranché

  Alimentation :
  * Avec la bande externe : jack 5 V branché sur la carte, Nano sur USB,
    seulement les GND reliés (pas le 5V du Nano).
  * LED D1 seule : jack débranché, 5V du Nano vers la broche 8.

  Bibliothèque nécessaire : « Adafruit NeoPixel »
  (Outils, Gérer les bibliothèques, chercher « Adafruit NeoPixel », Installer).

  Le même code compile pour l'ATtiny85 (ATTinyCore, 8 MHz internal) :
  les broches sont choisies automatiquement plus bas.
*/

#include <Adafruit_NeoPixel.h>

// ---------------------------------------------------------------------------
// Broches : choix automatique selon la carte sélectionnée dans l'IDE
// ---------------------------------------------------------------------------
#if defined(__AVR_ATtiny85__) || defined(__AVR_ATtiny45__) || defined(__AVR_ATtiny25__)
  #define PIN_LED     0   // PB0, broche 5 du support U1
  #define PIN_BOUTON  3   // PB3, broche 2 du support U1
  // Pas de moniteur série sur l'ATtiny85 (PB0 est déjà utilisée par la LED).
#else
  #define PIN_LED     6   // D6 du Nano
  #define PIN_BOUTON  2   // D2 du Nano
  #define AVEC_SERIE      // messages sur le moniteur série
#endif

// ---------------------------------------------------------------------------
// Réglages
// ---------------------------------------------------------------------------
#define NB_LED_CARTE   1     // LED D1 soudée sur la carte
#define NB_LED_BANDE   30    // LED de la bande externe (mettre 0 si pas de bande)
#define NB_LED         (NB_LED_CARTE + NB_LED_BANDE)

// Luminosité globale, de 0 à 255. Valeur basse par défaut : 30 LED en blanc à
// pleine puissance consomment environ 1,8 A, proche de la limite du bloc secteur.
#define LUMINOSITE     40

#define ANTIREBOND_MS  30    // durée pendant laquelle le bouton doit rester stable
#define PERIODE_MS     20    // rafraîchissement des animations (50 images par seconde)

#define NB_MODES       5
#define MODE_TEST          0
#define MODE_ARC_EN_CIEL   1
#define MODE_CHENILLARD    2
#define MODE_RESPIRATION   3
#define MODE_ETEINT        4

// Le bouton relie la broche à la masse : il lit LOW quand on appuie.
#define APPUYE  LOW

Adafruit_NeoPixel leds(NB_LED, PIN_LED, NEO_GRB + NEO_KHZ800);

uint8_t mode = MODE_TEST;
unsigned long debutMode = 0;        // instant du dernier changement de mode
unsigned long derniereImage = 0;    // instant du dernier rafraîchissement

// ---------------------------------------------------------------------------
// Bouton avec anti rebond logiciel.
// Renvoie true une seule fois par appui, au moment où l'on appuie.
// ---------------------------------------------------------------------------
bool nouvelAppui() {
  static bool etatStable = !APPUYE;
  static bool dernierEtatLu = !APPUYE;
  static unsigned long dernierChangement = 0;

  bool lu = digitalRead(PIN_BOUTON);
  unsigned long maintenant = millis();

  // L'état lu vient de changer : on relance le chronomètre.
  if (lu != dernierEtatLu) {
    dernierEtatLu = lu;
    dernierChangement = maintenant;
  }

  // L'état est resté le même assez longtemps : on l'accepte.
  if (maintenant - dernierChangement >= ANTIREBOND_MS && lu != etatStable) {
    etatStable = lu;
    if (etatStable == APPUYE) {
      return true;
    }
  }
  return false;
}

// ---------------------------------------------------------------------------
// Messages série (seulement sur le Nano)
// ---------------------------------------------------------------------------
void afficher(const __FlashStringHelper *texte) {
#ifdef AVEC_SERIE
  Serial.println(texte);
#endif
}

void afficherMode() {
#ifdef AVEC_SERIE
  Serial.print(F("Mode "));
  Serial.print(mode);
  Serial.print(F(" : "));
#endif
  switch (mode) {
    case MODE_TEST:        afficher(F("test des couleurs")); break;
    case MODE_ARC_EN_CIEL: afficher(F("arc en ciel")); break;
    case MODE_CHENILLARD:  afficher(F("chenillard")); break;
    case MODE_RESPIRATION: afficher(F("respiration")); break;
    case MODE_ETEINT:      afficher(F("eteint")); break;
  }
}

// ---------------------------------------------------------------------------
// Animations. Chaque fonction reçoit le temps écoulé depuis le début du mode
// et calcule l'image à afficher. Aucune n'utilise delay(), pour que le bouton
// réponde tout de suite.
// ---------------------------------------------------------------------------
void animTest(unsigned long t) {
  static uint8_t derniereEtape = 255;
  uint8_t etape = (t / 1000) % 4;   // change de couleur chaque seconde
  uint32_t couleur;

  switch (etape) {
    case 0:  couleur = leds.Color(255, 0, 0);     break;   // rouge
    case 1:  couleur = leds.Color(0, 255, 0);     break;   // vert
    case 2:  couleur = leds.Color(0, 0, 255);     break;   // bleu
    default: couleur = leds.Color(255, 255, 255); break;   // blanc
  }
  leds.fill(couleur);

  // On affiche le nom de la couleur seulement quand elle change.
  if (t < PERIODE_MS) derniereEtape = 255;
  if (etape != derniereEtape) {
    derniereEtape = etape;
    switch (etape) {
      case 0:  afficher(F("  rouge")); break;
      case 1:  afficher(F("  vert"));  break;
      case 2:  afficher(F("  bleu"));  break;
      default: afficher(F("  blanc")); break;
    }
  }
}

void animArcEnCiel(unsigned long t) {
  // La teinte va de 0 à 65535 et fait un tour complet en environ 5 secondes.
  uint16_t teinteDepart = (uint16_t)(t * 13);
  for (uint16_t i = 0; i < NB_LED; i++) {
    uint16_t teinte = teinteDepart + (uint32_t)i * 65536UL / NB_LED;
    leds.setPixelColor(i, leds.gamma32(leds.ColorHSV(teinte)));
  }
}

void animChenillard(unsigned long t) {
  uint16_t position = (t / 60) % NB_LED;   // avance d'une LED toutes les 60 ms
  leds.clear();
  leds.setPixelColor(position, leds.Color(0, 200, 255));
  // Petite traîne derrière le point lumineux.
  if (position >= 1) leds.setPixelColor(position - 1, leds.Color(0, 50, 64));
  if (position >= 2) leds.setPixelColor(position - 2, leds.Color(0, 12, 16));
}

void animRespiration(unsigned long t) {
  // sine8 donne une sinusoïde entre 0 et 255 ; un cycle dure environ 3 secondes.
  uint8_t niveau = Adafruit_NeoPixel::sine8((uint8_t)(t / 12));
  niveau = Adafruit_NeoPixel::gamma8(niveau);
  // Blanc chaud : beaucoup de rouge, un peu de vert, très peu de bleu.
  leds.fill(leds.Color(niveau, (uint16_t)niveau * 120 / 255, (uint16_t)niveau * 20 / 255));
}

// ---------------------------------------------------------------------------
// Séquence de démarrage : rouge, vert, bleu, puis extinction.
// ---------------------------------------------------------------------------
void sequenceDemarrage() {
  afficher(F("Demarrage : rouge, vert, bleu"));
  leds.fill(leds.Color(255, 0, 0)); leds.show(); delay(500);
  leds.fill(leds.Color(0, 255, 0)); leds.show(); delay(500);
  leds.fill(leds.Color(0, 0, 255)); leds.show(); delay(500);
  leds.clear();                     leds.show(); delay(200);
}

void setup() {
#ifdef AVEC_SERIE
  Serial.begin(9600);
  Serial.println();
  Serial.println(F("Test carte pilote v2, workshop PCB Robopoly"));
  Serial.print(F("Nombre de LED : "));
  Serial.println(NB_LED);
#endif

  // Pas de INPUT_PULLUP : la résistance de rappel R2 (10 kOhm) est déjà sur la carte.
  pinMode(PIN_BOUTON, INPUT);

  leds.begin();
  leds.setBrightness(LUMINOSITE);
  leds.clear();
  leds.show();

  sequenceDemarrage();

  debutMode = millis();
  afficherMode();
}

void loop() {
  unsigned long maintenant = millis();

  if (nouvelAppui()) {
    mode = (mode + 1) % NB_MODES;
    debutMode = maintenant;
    afficherMode();
    derniereImage = 0;   // rafraîchir tout de suite
  }

  if (maintenant - derniereImage < PERIODE_MS) {
    return;
  }
  derniereImage = maintenant;

  unsigned long t = maintenant - debutMode;
  switch (mode) {
    case MODE_TEST:        animTest(t);        break;
    case MODE_ARC_EN_CIEL: animArcEnCiel(t);   break;
    case MODE_CHENILLARD:  animChenillard(t);  break;
    case MODE_RESPIRATION: animRespiration(t); break;
    default:               leds.clear();       break;
  }
  leds.show();
}
